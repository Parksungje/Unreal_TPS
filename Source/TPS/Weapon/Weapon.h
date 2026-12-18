#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class ATPSCharacter;

UENUM(BlueprintType)
enum class EFireType : uint8
{
	EF_Projectile UMETA(DisplayName = "Projectile"),
	EF_LineTrace  UMETA(DisplayName = "LineTrace"),
};

UCLASS()
class TPS_API AWeapon : public AActor
{
	GENERATED_BODY()

public:
	AWeapon();

	virtual void StartFire(ATPSCharacter* OwnerCharacter);
	virtual void StopFire();
	virtual void Reload();

	bool CanReload() const { return AmmoRemainCount < AmmoMaxCount; }
	int32 GetAmmoMaxCount() const { return AmmoMaxCount; }
	int32 GetAmmoRemainCount() const { return AmmoRemainCount; }
	float GetReloadingDelayTime() const { return ReloadingDelayTime; }

	void PlayHitEffect(const FTransform& HitTransform) const;

protected:
	virtual void BeginPlay() override;

	void FireWithProjectile();
	void FireWithLineTrace();
	bool TryConsumeAmmo(ATPSCharacter* Character);
	void ShowAmmo() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class USkeletalMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, Category = HitEffect)
	TObjectPtr<class UParticleSystem> HitEffect;

	UPROPERTY(EditAnywhere, Category = Properties)
	int32 AmmoMaxCount = 30;

	UPROPERTY(EditAnywhere, Category = Properties)
	int32 AmmoRemainCount = 30;

	UPROPERTY(EditAnywhere, Category = Properties)
	float ReloadingDelayTime = 3.0f;

	UPROPERTY(EditAnywhere, Category = Properties)
	float TraceDistance = 5000.0f;

	UPROPERTY(EditAnywhere, Category = Properties)
	float FireInterval = 0.1f;

	UPROPERTY(EditAnywhere, Category = Properties)
	EFireType Firetype = EFireType::EF_LineTrace;

private:
	FTimerHandle FireTimerHandle;
	TWeakObjectPtr<ATPSCharacter> Shooter;
};
