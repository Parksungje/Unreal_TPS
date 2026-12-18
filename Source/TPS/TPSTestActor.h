#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TPSTestActor.generated.h"

UCLASS()
class TPS_API ATPSTestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	ATPSTestActor();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> Body;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> Water;
};
