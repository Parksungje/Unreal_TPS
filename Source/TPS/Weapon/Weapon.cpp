#include "Weapon/Weapon.h"
#include "Character/TPSCharacter.h"
#include "Weapon/Bullet.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "TimerManager.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(MeshComponent);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshRef(
		TEXT("/Script/Engine.SkeletalMesh'/Game/Art/FPS_Weapon_Bundle/Weapons/Meshes/AR4/SK_AR4.SK_AR4'"));
	if (MeshRef.Succeeded())
	{
		MeshComponent->SetSkeletalMesh(MeshRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UParticleSystem> HitEffectRef(
		TEXT("/Script/Engine.ParticleSystem'/Game/_Art/Effect/PT_Effect.PT_Effect'"));
	if (HitEffectRef.Succeeded())
	{
		HitEffect = HitEffectRef.Object;
	}
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	AmmoRemainCount = AmmoMaxCount;
}

void AWeapon::StartFire(ATPSCharacter* OwnerCharacter)
{
	if (OwnerCharacter == nullptr)
		return;

	Shooter = OwnerCharacter;

	switch (Firetype)
	{
	case EFireType::EF_Projectile:
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AWeapon::FireWithProjectile, FireInterval, true);
		break;
	case EFireType::EF_LineTrace:
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AWeapon::FireWithLineTrace, FireInterval, true);
		break;
	}
}

void AWeapon::StopFire()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AWeapon::Reload()
{
	StopFire();
	AmmoRemainCount = AmmoMaxCount;
	ShowAmmo();
}

void AWeapon::PlayHitEffect(const FTransform& HitTransform) const
{
	if (HitEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitEffect, HitTransform);
	}
}

bool AWeapon::TryConsumeAmmo(ATPSCharacter* Character)
{
	if (AmmoRemainCount > 0)
	{
		--AmmoRemainCount;
		return true;
	}

	Character->StopAnimMontage(Character->GetCurrentMontage());
	StopFire();
	return false;
}

void AWeapon::FireWithProjectile()
{
	ATPSCharacter* Character = Shooter.Get();
	if (Character == nullptr || !TryConsumeAmmo(Character))
		return;

	const FTransform FireTransform = MeshComponent->GetSocketTransform(TEXT("FireSocket"));

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = Character;

	ABullet* Bullet = GetWorld()->SpawnActor<ABullet>(ABullet::StaticClass(),
		FireTransform.GetLocation(), FireTransform.Rotator(), SpawnParameters);
	if (Bullet)
	{
		Bullet->Fire(FireTransform.GetRotation().GetForwardVector());
	}

	ShowAmmo();
}

void AWeapon::FireWithLineTrace()
{
	ATPSCharacter* Character = Shooter.Get();
	if (Character == nullptr || !TryConsumeAmmo(Character))
		return;

	const FVector Start = MeshComponent->GetSocketLocation(TEXT("FireSocket"));
	const FVector End = Start + Character->GetActorForwardVector() * TraceDistance;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Character);
	QueryParams.AddIgnoredActor(this);

	FHitResult HitResult;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, QueryParams);
	if (bHit)
	{
		PlayHitEffect(FTransform(HitResult.ImpactPoint));
	}

	ShowAmmo();

#if ENABLE_DRAW_DEBUG
	DrawDebugLine(GetWorld(), Start, End, bHit ? FColor::Green : FColor::Red, false, 1.0f);
#endif
}

void AWeapon::ShowAmmo() const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan,
			FString::Printf(TEXT("Ammo: %d / %d"), AmmoRemainCount, AmmoMaxCount));
	}
}
