#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TPSCharacter.generated.h"

struct FInputActionValue;
class AWeapon;
class UTPSAnimInstance;

UCLASS()
class TPS_API ATPSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATPSCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void AttachWeapon(TSubclassOf<AWeapon> NewWeapon);
	void StartReloading();
	void FinishReloading();

protected:
	virtual void BeginPlay() override;

	void Input_Move(const FInputActionValue& InputValue);
	void Input_Turn(const FInputActionValue& InputValue);
	void Input_Sprint(const FInputActionValue& InputValue);
	void Input_Fire(const FInputActionValue& InputValue);
	void Input_StopFire(const FInputActionValue& InputValue);
	void Input_Reload(const FInputActionValue& InputValue);

	UTPSAnimInstance* GetTPSAnimInstance() const;

	UPROPERTY(EditAnywhere, Category = Weapon)
	TSubclassOf<AWeapon> WeaponClass;

	UPROPERTY(EditAnywhere, Category = Weapon)
	TObjectPtr<AWeapon> EquipWeapon;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UCameraComponent> Camera;

	UPROPERTY(EditAnywhere, Category = Movement)
	float WalkSpeed = 300.0f;

	UPROPERTY(EditAnywhere, Category = Movement)
	float SprintSpeed = 2000.0f;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputMappingContext> IMCDefault;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> TurnAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> SprintAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> FireAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<class UInputAction> ReloadAction;

private:
	FTimerHandle ReloadTimerHandle;
	bool bIsReloading = false;
};
