#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HW3GameMode.generated.h"

UCLASS()
class HW3_API AHW3GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHW3GameMode();

	virtual void StartPlay() override;

private:
	void SetupPlaySession();
	void AimCameraAtGrid(const class AGameGrid* Grid, const FVector& GridOrigin) const;
};
