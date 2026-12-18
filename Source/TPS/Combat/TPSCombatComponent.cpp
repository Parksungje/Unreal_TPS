#include "Combat/TPSCombatComponent.h"
#include "Animation/TPSAnimInstance.h"
#include "Character/TPSCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Weapon/Weapon.h"

UTPSCombatComponent::UTPSCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	static ConstructorHelpers::FClassFinder<AWeapon> WeaponClassRef(
		TEXT("/Script/Engine.Blueprint'/Game/BluePrints/BP_Weapon.BP_Weapon_C'"));
	if (WeaponClassRef.Succeeded())
	{
		WeaponClass = WeaponClassRef.Class;
	}
}

void UTPSCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	EquipWeapon(WeaponClass ? WeaponClass : TSubclassOf<AWeapon>(AWeapon::StaticClass()));
}

void UTPSCombatComponent::EquipWeapon(TSubclassOf<AWeapon> NewWeapon)
{
	ATPSCharacter* Character = GetCharacter();
	if (!NewWeapon || Character == nullptr)
		return;

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = Character;
	CurrentWeapon = GetWorld()->SpawnActor<AWeapon>(NewWeapon, SpawnParameters);
	if (CurrentWeapon == nullptr)
		return;

	if (const USkeletalMeshSocket* Socket = Character->GetMesh()->GetSocketByName(WeaponSocketName))
	{
		Socket->AttachActor(CurrentWeapon, Character->GetMesh());
	}
}

void UTPSCombatComponent::StartFire()
{
	if (CurrentWeapon == nullptr || bIsReloading)
		return;

	CurrentWeapon->StartFire(GetCharacter());

	if (UTPSAnimInstance* AnimInstance = GetAnimInstance())
	{
		AnimInstance->PlayFireMontage();
	}
}

void UTPSCombatComponent::StopFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}
}

void UTPSCombatComponent::StartReloading()
{
	if (CurrentWeapon == nullptr || bIsReloading || !CurrentWeapon->CanReload())
		return;

	bIsReloading = true;
	CurrentWeapon->StopFire();

	if (UTPSAnimInstance* AnimInstance = GetAnimInstance())
	{
		AnimInstance->PlayReloadMontage();
	}

	GetWorld()->GetTimerManager().SetTimer(ReloadTimerHandle, this, &UTPSCombatComponent::FinishReloading,
		CurrentWeapon->GetReloadingDelayTime(), false);
}

void UTPSCombatComponent::FinishReloading()
{
	bIsReloading = false;

	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}

	if (UTPSAnimInstance* AnimInstance = GetAnimInstance())
	{
		AnimInstance->StopAllMontages(0.2f);
	}
}

ATPSCharacter* UTPSCombatComponent::GetCharacter() const
{
	return Cast<ATPSCharacter>(GetOwner());
}

UTPSAnimInstance* UTPSCombatComponent::GetAnimInstance() const
{
	const ATPSCharacter* Character = GetCharacter();
	return Character ? Cast<UTPSAnimInstance>(Character->GetMesh()->GetAnimInstance()) : nullptr;
}
