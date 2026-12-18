#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TPSCombatComponent.generated.h"

class AWeapon;
class ATPSCharacter;
class UTPSAnimInstance;

UCLASS(ClassGroup = (Combat), meta = (BlueprintSpawnableComponent))
class TPS_API UTPSCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTPSCombatComponent();

	void StartFire();
	void StopFire();
	void StartReloading();

	bool IsReloading() const { return bIsReloading; }
	AWeapon* GetCurrentWeapon() const { return CurrentWeapon; }

protected:
	virtual void BeginPlay() override;

	void EquipWeapon(TSubclassOf<AWeapon> NewWeapon);
	void FinishReloading();

	ATPSCharacter* GetCharacter() const;
	UTPSAnimInstance* GetAnimInstance() const;

	UPROPERTY(EditAnywhere, Category = Weapon)
	TSubclassOf<AWeapon> WeaponClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Weapon)
	TObjectPtr<AWeapon> CurrentWeapon;

	UPROPERTY(EditAnywhere, Category = Weapon)
	FName WeaponSocketName = TEXT("WeaponSocket");

private:
	FTimerHandle ReloadTimerHandle;
	bool bIsReloading = false;
};
