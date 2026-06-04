#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameGrid.h"
#include "GameSlot.generated.h"

class AUnitBase;
class UBoxComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EGridState : uint8
{
	GS_Default UMETA(DisplayName = "Default"),
	GS_Highlight UMETA(DisplayName = "Highlight"),
	GS_Selected UMETA(DisplayName = "Selected")
};

UCLASS()
class HW3_API AGameSlot : public AActor
{
	GENERATED_BODY()

public:
	AGameSlot();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	void SetState(EGridState NewState);

	UFUNCTION(BlueprintPure, Category = "Grid")
	EGridState GetGridState() const { return GridState; }

	UFUNCTION(BlueprintCallable, Category = "Grid")
	void SetGridPosition(uint8 Row, uint8 Col);

	UFUNCTION(BlueprintPure, Category = "Grid")
	FSGridPosition GetGridPosition() const { return GridPosition; }

	UFUNCTION(BlueprintPure, Category = "Grid")
	bool IsOccupied() const { return OccupyingUnit != nullptr; }

	UFUNCTION(BlueprintCallable, Category = "Grid")
	void SetOccupyingUnit(AUnitBase* Unit);

	UFUNCTION(BlueprintPure, Category = "Grid")
	AUnitBase* GetOccupyingUnit() const { return OccupyingUnit; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> BoxComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PlaneMesh;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	EGridState GridState = EGridState::GS_Default;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	FSGridPosition GridPosition;

	UPROPERTY()
	TObjectPtr<AUnitBase> OccupyingUnit;

private:
	void ApplyVisualState();
};
