#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TPSEnemy.generated.h"

UCLASS()
class ATPSEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ATPSEnemy();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
