#include "ShooterEnemy.h"

#include "ShooterPlayer.h"
#include "ShooterGameState.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

AShooterEnemy::AShooterEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	RootComponent = Collision;

	Collision->SetGenerateOverlapEvents(true);

	Collision->OnComponentBeginOverlap.AddDynamic(this, &AShooterEnemy::OnCollisionBeginOverlap);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Drone"));
	Mesh->SetupAttachment(RootComponent);
}

void AShooterEnemy::BeginPlay()
{
	Super::BeginPlay();

	Target = UGameplayStatics::GetActorOfClass(this, AShooterPlayer::StaticClass());
}

void AShooterEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(Target))
	{
		Destroy();
		return;
	}

	FindDirection();

	const FVector NewLocation = GetActorLocation() + Direction * Speed * DeltaTime;

	SetActorLocation(NewLocation, true);

	const FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), Target->GetActorLocation());
	const FRotator TargetRotation(0.0f, LookAtRotation.Yaw, 0.0f);
	const FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, 0.2f, 1.0f);

	SetActorRotation(NewRotation);
}

void AShooterEnemy::FindDirection()
{
	if (!IsValid(Target))
	{
		Direction = FVector::ZeroVector;
		return;
	}

	Direction = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal(0.0001f);
}

void AShooterEnemy::OnCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AShooterPlayer* Player = Cast<AShooterPlayer>(OtherActor);
	if (!Player)
	{
		return;
	}

	float Difficult = 1.0f;

	if (AShooterGameState* GameState = Cast<AShooterGameState>(UGameplayStatics::GetGameState(this)))
	{
		Difficult = GameState->Difficult;
	}

	const float DamageAmount = FMath::RandRange(2.0f, 5.0f) * Difficult;

	Player->ApplyDamage(DamageAmount);

	const FVector DeathLocation = GetActorLocation();

	if (DeathEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this,
			DeathEffect,
			DeathLocation,
			FRotator::ZeroRotator,
			FVector(0.2f)
		);
	}

	if (ExplosionSound)
	{
		const float Pitch = FMath::RandRange(0.85f, 1.15f);
		UGameplayStatics::PlaySound2D(this, ExplosionSound, 1.0f, Pitch);
	}

	if (HitSound)
	{
		UGameplayStatics::PlaySound2D(this, HitSound, 0.5f);
	}

	Destroy();
}