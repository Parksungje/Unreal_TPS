#include "Character/TPSCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Combat/TPSCombatComponent.h"

namespace
{
	template <typename T>
	T* LoadObjectRef(const TCHAR* Path)
	{
		ConstructorHelpers::FObjectFinder<T> Finder(Path);
		return Finder.Succeeded() ? Finder.Object : nullptr;
	}
}

ATPSCharacter::ATPSCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationYaw = true;
	JumpMaxCount = 2;

	GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -88.0f));
	GetMesh()->SetRelativeRotation(FRotator(0.0f, -99.0f, 0.0f));

	if (USkeletalMesh* Mesh = LoadObjectRef<USkeletalMesh>(
		TEXT("/Script/Engine.SkeletalMesh'/Game/Art/MilitaryCharDark/MW_Style2_Male.MW_Style2_Male'")))
	{
		GetMesh()->SetSkeletalMesh(Mesh);
	}

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 500.0f;
	SpringArm->SetRelativeRotation(FRotator(-30.0f, 0.0f, 0.0f));
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->SocketOffset = FVector(0.0f, 50.0f, 50.0f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	Combat = CreateDefaultSubobject<UTPSCombatComponent>(TEXT("Combat"));

	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);

	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceRef(
		TEXT("/Script/Engine.AnimBlueprint'/Game/Animation/ABP_Character.ABP_Character_C'"));
	if (AnimInstanceRef.Succeeded())
	{
		GetMesh()->SetAnimClass(AnimInstanceRef.Class);
	}

	IMCDefault = LoadObjectRef<UInputMappingContext>(
		TEXT("/Script/EnhancedInput.InputMappingContext'/Game/Input/IMC_Default.IMC_Default'"));
	JumpAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Jump.IA_Jump'"));
	MoveAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Move.IA_Move'"));
	TurnAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Turn.IA_Turn'"));
	SprintAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Sprint.IA_Sprint'"));
	FireAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Fire.IA_Fire'"));
	ReloadAction = LoadObjectRef<UInputAction>(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Reload.IA_Reload'"));
}

void ATPSCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	if (const APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(IMCDefault, 0);
		}
	}
}

void ATPSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	Input->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
	Input->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATPSCharacter::Input_Move);
	Input->BindAction(TurnAction, ETriggerEvent::Triggered, this, &ATPSCharacter::Input_Turn);
	Input->BindAction(SprintAction, ETriggerEvent::Started, this, &ATPSCharacter::Input_Sprint);
	Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &ATPSCharacter::Input_Sprint);
	Input->BindAction(FireAction, ETriggerEvent::Started, this, &ATPSCharacter::Input_Fire);
	Input->BindAction(FireAction, ETriggerEvent::Completed, this, &ATPSCharacter::Input_StopFire);
	Input->BindAction(ReloadAction, ETriggerEvent::Started, this, &ATPSCharacter::Input_Reload);
}

void ATPSCharacter::Input_Move(const FInputActionValue& InputValue)
{
	const FVector2D MovementVector = InputValue.Get<FVector2D>();

	AddMovementInput(GetActorForwardVector(), MovementVector.X);
	AddMovementInput(GetActorRightVector(), MovementVector.Y);
}

void ATPSCharacter::Input_Turn(const FInputActionValue& InputValue)
{
	const FVector2D LookAxisVector = InputValue.Get<FVector2D>();

	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void ATPSCharacter::Input_Sprint(const FInputActionValue& InputValue)
{
	GetCharacterMovement()->MaxWalkSpeed = InputValue.Get<bool>() ? SprintSpeed : WalkSpeed;
}

void ATPSCharacter::Input_Fire(const FInputActionValue& InputValue)
{
	Combat->StartFire();
}

void ATPSCharacter::Input_StopFire(const FInputActionValue& InputValue)
{
	Combat->StopFire();
}

void ATPSCharacter::Input_Reload(const FInputActionValue& InputValue)
{
	Combat->StartReloading();
}
