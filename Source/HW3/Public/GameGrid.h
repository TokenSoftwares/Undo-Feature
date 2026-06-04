#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameGrid.generated.h"

class AGameSlot;

USTRUCT(BlueprintType)
struct FSGridPosition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	uint8 Row = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	uint8 Col = 0;

	bool operator==(const FSGridPosition& Other) const
	{
		return Row == Other.Row && Col == Other.Col;
	}
};

UCLASS()
class HW3_API AGameGrid : public AActor
{
	GENERATED_BODY()

public:
	AGameGrid();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	AGameSlot* GetSlot(uint8 Row, uint8 Col) const;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	AGameSlot* GetSlotAtPosition(const FSGridPosition& Position) const;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	static AGameSlot* FindSlot(const FSGridPosition& Position);

	UFUNCTION(BlueprintPure, Category = "Grid")
	static AGameGrid* GetGameGrid() { return GameGridInstance; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	uint8 NumRows = 8;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	uint8 NumCols = 8;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float CellSize = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	TSubclassOf<AGameSlot> GridClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	TArray<AGameSlot*> GridActors;

	void BuildGrid();
	void InitializeSlotPositions();

private:
	void FinishGridSetup();

	static AGameGrid* GameGridInstance;

	UPROPERTY()
	TArray<UChildActorComponent*> SlotComponents;
};
