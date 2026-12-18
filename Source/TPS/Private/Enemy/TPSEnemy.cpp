#include "Enemy/TPSEnemy.h"

ATPSEnemy::ATPSEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshRef(TEXT
	("/Script/Engine.SkeletalMesh'/Game/Art/Enemy/Model/vampire_a_lusth.vampire_a_lusth'"));

	if (MeshRef.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(MeshRef.Object);
		GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -80.0f));
		GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
		GetMesh()->SetRelativeScale3D(FVector(0.84f));
	}
}

void ATPSEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

void ATPSEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATPSEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

