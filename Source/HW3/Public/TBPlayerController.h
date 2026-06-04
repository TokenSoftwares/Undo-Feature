#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Engine/HitResult.h"
#include "TBPlayerController.generated.h"

class AGameManager;

UCLASS()
class HW3_API ATBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATBPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

protected:
	void OnLeftMouseClick();
	void OnBackspacePressed();
	void RefreshGameManager();
	bool PickUnderCursor(FHitResult& OutHit) const;

	UPROPERTY()
	TObjectPtr<AGameManager> GameManager;
};
