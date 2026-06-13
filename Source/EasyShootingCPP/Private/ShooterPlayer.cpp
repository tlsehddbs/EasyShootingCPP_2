// Fill out your copyright notice in the Description page of Project Settings.

#include "ShooterPlayer.h"

#include "Bullet.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

AShooterPlayer::AShooterPlayer()
{
	PrimaryActorTick.bCanEverTick = true;

	// 혹시나
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	BoxComp = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	RootComponent = BoxComp;

	BodyMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SpaceShip"));
	BodyMeshComp->SetupAttachment(RootComponent);

	FirePositionL = CreateDefaultSubobject<USceneComponent>(TEXT("FirePositionL"));
	FirePositionL->SetupAttachment(RootComponent);

	FirePositionR = CreateDefaultSubobject<USceneComponent>(TEXT("FirePositionR"));
	FirePositionR->SetupAttachment(RootComponent);
}

void AShooterPlayer::BeginPlay()
{
	Super::BeginPlay();

	HP = MaxHP;
	IsDead = false;
	CurrentVelocity = FVector::ZeroVector;
	
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		PC->bShowMouseCursor = true;
		
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}

	// 위젯 연결
	if (WBPHUDClass)
	{
		Widget = CreateWidget<UUserWidget>(PC, WBPHUDClass);
		if (Widget)
		{
			Widget->AddToViewport();
		}
	}
}

void AShooterPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsDead)
	{
		return;
	}

	MouseTracking();

	IsInput = !Direction.IsNearlyZero();
	if (IsInput)
	{
		const FVector TargetVelocity = Direction.GetClampedToMaxSize(1.0f) * MaxSpeed;

		CurrentVelocity = FMath::VInterpConstantTo(CurrentVelocity, TargetVelocity, DeltaTime, Acceleration);
	}
	else
	{
		CurrentVelocity = FMath::VInterpConstantTo(CurrentVelocity, FVector::ZeroVector, DeltaTime, Deceleration);
	}

	FVector NewLocation = GetActorLocation() + CurrentVelocity * DeltaTime;

	// 너무 멀리 나가지 않도록
	NewLocation.X = FMath::Clamp(NewLocation.X, -600.0f, 600.0f);
	NewLocation.Y = FMath::Clamp(NewLocation.Y, -1000.0f, 1000.0f);

	SetActorLocation(NewLocation);
}

void AShooterPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	APlayerController* PC = Cast<APlayerController>(Controller);
	if (PC)
	{
		auto Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(Imc_Shooter, 0);
		}
	}

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (!EnhancedInput)
	{
		return;
	}

	if (Ia_Move)
	{
		EnhancedInput->BindAction(Ia_Move, ETriggerEvent::Triggered, this, &AShooterPlayer::Move);
		EnhancedInput->BindAction(Ia_Move, ETriggerEvent::Completed, this, &AShooterPlayer::StopMove);
	}

	if (Ia_Fire)
	{
		EnhancedInput->BindAction(Ia_Fire, ETriggerEvent::Started, this, &AShooterPlayer::StartFire);
		EnhancedInput->BindAction(Ia_Fire, ETriggerEvent::Completed, this, &AShooterPlayer::StopFire);
	}

	if (Ia_ToggleFireMode)
	{
		EnhancedInput->BindAction(Ia_ToggleFireMode, ETriggerEvent::Started, this, &AShooterPlayer::ToggleFireMode);
	}
}

void AShooterPlayer::Move(const FInputActionValue& Value)
{
	const FVector2D MoveValue = Value.Get<FVector2D>();

	Direction.X = MoveValue.Y;
	Direction.Y = MoveValue.X;
	Direction.Z = 0.0f;
}

void AShooterPlayer::StopMove(const FInputActionValue& Value)
{
	Direction = FVector::ZeroVector;
}

void AShooterPlayer::MouseTracking()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return;
	}

	FHitResult HitResult;
	PC->GetHitResultUnderCursor(ECC_Visibility, true, HitResult);

	if (!HitResult.bBlockingHit)
	{
		return;
	}

	const FRotator LookAtRotation = (HitResult.Location - GetActorLocation()).Rotation();
	const FRotator TargetRotation(0.0f, LookAtRotation.Yaw, 0.0f);
	const FRotator ToRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, 0.2f, 1.0f);

	SetActorRotation(ToRotation);
}

void AShooterPlayer::StartFire()
{
	IsFiring = true;

	switch (FireMode)
	{
	case E_FireMode::Single:
		FireBullet();
		break;

	case E_FireMode::Auto:
		FireBullet();
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AShooterPlayer::FireBullet, FireRate, true);
		break;
	}
}

void AShooterPlayer::StopFire()
{
	IsFiring = false;

	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AShooterPlayer::FireBullet()
{
	if (IsDead || !BulletClass)
	{
		return;
	}

	if (FirePositionL)
	{
		ABullet* BulletL = GetWorld()->SpawnActor<ABullet>(BulletClass, FirePositionL->GetComponentLocation(), GetActorRotation());
		if (BulletL)
		{
			BulletL->Direction = GetActorForwardVector();
		}
	}

	if (FirePositionR)
	{
		ABullet* BulletR = GetWorld()->SpawnActor<ABullet>(BulletClass, FirePositionR->GetComponentLocation(), GetActorRotation());
		if (BulletR)
		{
			BulletR->Direction = GetActorForwardVector();
		}
	}

	if (FireSound)
	{
		const float Pitch = FMath::RandRange(0.95f, 1.05f);
		UGameplayStatics::PlaySound2D(this, FireSound, 1.0f, Pitch);
	}
}

void AShooterPlayer::ToggleFireMode()
{
	if (InterfaceSound)
	{
		UGameplayStatics::PlaySound2D(this, InterfaceSound);
	}

	if (FireMode == E_FireMode::Single)
	{
		FireMode = E_FireMode::Auto;
	}
	else
	{
		FireMode = E_FireMode::Single;
	}
}

void AShooterPlayer::ApplyDamage(float Amount)
{
	if (IsDead)
	{
		return;
	}

	HP -= Amount;

	if (HP <= 0.0f)
	{
		Dead();
	}
}

void AShooterPlayer::AddScore(int32 Amount)
{
	Score += Amount;
}

void AShooterPlayer::Dead()
{
	if (IsDead)
	{
		return;
	}

	IsDead = true;
	
	const FVector DeathLocation = GetActorLocation();

	if (DeathEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, DeathEffect, DeathLocation, FRotator::ZeroRotator, FVector(100.0f));
	}

	if (DeathSound)
	{
		UGameplayStatics::PlaySound2D(this, DeathSound);
	}

	// 모든 위젯 제거
	UWidgetLayoutLibrary::RemoveAllWidgets(this);

	// GameOver 위젯 표시
	if (WBPGameOverClass)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		UUserWidget* GameOverWidget = CreateWidget<UUserWidget>(PC, WBPGameOverClass);
	
		if (GameOverWidget)
		{
			GameOverWidget->AddToViewport();
		}
	}

	Destroy();
}