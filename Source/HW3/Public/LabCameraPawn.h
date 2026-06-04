#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "LabCameraPawn.generated.h"

class UCameraComponent;

UCLASS()
class HW3_API ALabCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	ALabCameraPawn();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> Camera;
};
