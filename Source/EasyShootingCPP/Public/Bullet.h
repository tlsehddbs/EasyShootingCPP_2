// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Bullet.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UNiagaraSystem;
class USoundBase;

UCLASS(Blueprintable)
class EASYSHOOTINGCPP_API ABullet : public APawn
{
	GENERATED_BODY()

public:
	ABullet();

protected:
	virtual void BeginPlay() override;
	
private:
	virtual void Tick(float DeltaTime) override;

private:
	UFUNCTION()
	void OnCollisionBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UBoxComponent* Collision;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bullet")
	FVector Direction = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bullet")
	float Speed = 3000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bullet")
	float LifeTime = 3.0f;

	// Effects
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Effect")
	UNiagaraSystem* HitEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sound")
	USoundBase* HitSound;
};
