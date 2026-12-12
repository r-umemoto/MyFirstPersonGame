// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Engine/StaticMesh.h"
#include "Logging/LogMacros.h"
#include "MyFirstPersonGameCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  Holds basic configuration data for a weapon
 */
USTRUCT(BlueprintType)
struct FWeaponData
{
	GENERATED_BODY()

	/** Display name of the weapon */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
	FString WeaponName;

	/** Fire rate of the weapon */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon", meta = (ClampMin = "0.0"))
	float FireRate = 0.0f;

	/** Damage dealt per shot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon", meta = (ClampMin = "0.0"))
	float Damage = 0.0f;

	/** Optional static mesh asset for the weapon */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
	TSoftObjectPtr<UStaticMesh> WeaponMesh;
};

/**
 *  A basic first person character
 */
UCLASS(abstract)
class AMyFirstPersonGameCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;

	/** Character walking movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float MoveSpeed = 600.0f;

	/** Character vertical jump velocity */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta = (ClampMin = "0.0", Units = "cm/s"))
	float JumpZVelocity = 420.0f;

	/** Multiplier for look input sensitivity */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta = (ClampMin = "0.0"))
	float LookSensitivity = 1.0f;

	/** List of weapons available in the character's inventory */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
	TArray<FWeaponData> WeaponInventory;

	/** Index of the currently equipped weapon in WeaponInventory */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
	int32 CurrentWeaponIndex = 0;
	
public:
	AMyFirstPersonGameCharacter();

protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};

