#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameGrid.h"
#include "GameManager.generated.h"

class AGameGrid;
class AGameSlot;
class AUnitBase;
class Command;

UCLASS()
class HW3_API AGameManager : public AActor
{
	GENERATED_BODY()

public:
	AGameManager();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Game")
	void RegisterPlayerUnit(AUnitBase* Unit);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void OnUnitClicked(AUnitBase* Unit);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void OnSlotClicked(AGameSlot* Slot);

	UFUNCTION(BlueprintCallable, Category = "Game")
	bool UndoLastMove();

	UFUNCTION(BlueprintPure, Category = "Game")
	static AGameManager* GetGameManager() { return GameManagerInstance; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	TObjectPtr<AGameGrid> GameGrid;

	/** Grid cell where the player unit is placed at level start. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	FSGridPosition PlayerStartPosition;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	TObjectPtr<AUnitBase> PlayerUnit;

protected:
	UPROPERTY()
	TObjectPtr<AUnitBase> SelectedUnit;

	TArray<TSharedPtr<Command>> CommandPool;

	static AGameManager* GameManagerInstance;

	bool TryMoveUnitToSlot(AUnitBase* Unit, AGameSlot* TargetSlot);
	void ClearSlotHighlights();
};
