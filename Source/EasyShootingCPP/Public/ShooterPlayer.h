// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/Pawn.h"
#include "ShooterPlayer.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class USceneComponent;
class UUserWidget;
class UNiagaraSystem;
class USoundBase;
class ABullet;

UENUM(BlueprintType)
enum class E_FireMode : uint8
{
	Single UMETA(DisplayName="Single"),
	Auto   UMETA(DisplayName="Auto")
};

UCLASS(Blueprintable)
class EASYSHOOTINGCPP_API AShooterPlayer : public APawn
{
	GENERATED_BODY()

public:
	AShooterPlayer();

protected:
	virtual void BeginPlay() override;
	
private:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
	// 입력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	class UInputAction* Ia_Move;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	class UInputAction* Ia_Fire;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	class UInputAction* Ia_ToggleFireMode;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	class UInputMappingContext* Imc_Shooter;
	

public:
	UFUNCTION(BlueprintCallable)
	void Move(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintCallable)
	void StopMove(const FInputActionValue& Value);
	
	UFUNCTION(BlueprintCallable)
	void ApplyDamage(float Amount);

	UFUNCTION(BlueprintCallable)
	void AddScore(int32 Amount);

	UFUNCTION(BlueprintCallable)
	void Dead();

	UFUNCTION(BlueprintCallable)
	void FireBullet();

	UFUNCTION(BlueprintCallable)
	void StartFire();

	UFUNCTION(BlueprintCallable)
	void StopFire();

	UFUNCTION(BlueprintCallable)
	void ToggleFireMode();

	UFUNCTION(BlueprintCallable)
	void MouseTracking();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USphereComponent* BoxComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* BodyMeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* FirePositionL;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	USceneComponent* FirePositionR;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	int32 Score = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	float MaxHP = 200.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Player")
	float HP = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	FVector Direction = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Player")
	FVector CurrentVelocity = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	float Acceleration = 3000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	float Deceleration = 4000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Player")
	float MaxSpeed = 1200.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Player")
	bool IsDead = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Player")
	bool IsInput = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Player")
	bool IsFiring = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fire")
	E_FireMode FireMode = E_FireMode::Single;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fire")
	float FireRate = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Fire")
	TSubclassOf<ABullet> BulletClass;

	// Timer
	UPROPERTY(BlueprintReadOnly, Category="Fire")
	FTimerHandle FireTimerHandle;

	UPROPERTY(BlueprintReadOnly, Category="Fire")
	FTimerHandle AutoFireTimer;

	// Widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> WBPHUDClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> WBPGameOverClass;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="UI")
	UUserWidget* Widget = nullptr;

	// Effect
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Effect")
	UNiagaraSystem* DeathEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sound")
	USoundBase* FireSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sound")
	USoundBase* DeathSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sound")
	USoundBase* InterfaceSound;
};