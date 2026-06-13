#include "Bullet.h"

#include "ShooterEnemy.h"
#include "ShooterPlayer.h"

#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Components/BoxComponent.h"

ABullet::ABullet()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	RootComponent = Collision;

	Collision->SetGenerateOverlapEvents(true);
	Collision->OnComponentBeginOverlap.AddDynamic(this, &ABullet::OnCollisionBeginOverlap);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
}

void ABullet::BeginPlay()
{
	Super::BeginPlay();

	SetLifeSpan(LifeTime);

	if (!Direction.IsNearlyZero())
	{
		Direction = Direction.GetSafeNormal();
	}
}

void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FVector NewLocation = GetActorLocation() + Direction * Speed * DeltaTime;

	SetActorLocation(NewLocation);
}

void ABullet::OnCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	AShooterEnemy* Enemy = Cast<AShooterEnemy>(OtherActor);
	if (!Enemy)
	{
		return;
	}
	
	const FVector HitLocation = GetActorLocation();

	if (AShooterPlayer* Player = Cast<AShooterPlayer>(UGameplayStatics::GetPlayerPawn(this, 0)))
	{
		Player->AddScore(1);
	}

	if (HitEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this,
			HitEffect,
			HitLocation,
			FRotator::ZeroRotator,
			FVector(0.001f)
		);
	}

	if (HitSound)
	{
		const float Pitch = FMath::RandRange(0.85f, 1.15f);
		UGameplayStatics::PlaySound2D(this, HitSound, 1.0f, Pitch);
	}

	Enemy->Destroy();
	Destroy();
}