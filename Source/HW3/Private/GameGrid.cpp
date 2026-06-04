#include "GameGrid.h"
#include "GameSlot.h"
#include "Components/ChildActorComponent.h"
#include "TimerManager.h"

AGameGrid* AGameGrid::GameGridInstance = nullptr;

AGameGrid::AGameGrid()
{
	PrimaryActorTick.bCanEverTick = false;
	GridClass = AGameSlot::StaticClass();
}

void AGameGrid::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (GetWorld() && !GetWorld()->IsGameWorld())
	{
		BuildGrid();
		InitializeSlotPositions();
	}
}

void AGameGrid::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (AGameSlot* Slot : GridActors)
	{
		if (IsValid(Slot))
		{
			Slot->Destroy();
		}
	}
	GridActors.Empty();

	if (GameGridInstance == this)
	{
		GameGridInstance = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AGameGrid::BeginPlay()
{
	Super::BeginPlay();
	GameGridInstance = this;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimerForNextTick(this, &AGameGrid::FinishGridSetup);
	}
}

void AGameGrid::FinishGridSetup()
{
	BuildGrid();
	InitializeSlotPositions();
}

void AGameGrid::BuildGrid()
{
	for (UChildActorComponent* Component : SlotComponents)
	{
		if (Component)
		{
			Component->DestroyComponent();
		}
	}
	SlotComponents.Empty();

	for (AGameSlot* Slot : GridActors)
	{
		if (IsValid(Slot))
		{
			Slot->Destroy();
		}
	}
	GridActors.Empty();

	if (!GridClass)
	{
		GridClass = AGameSlot::StaticClass();
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector Origin = GetActorLocation();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (uint8 Row = 0; Row < NumRows; ++Row)
	{
		for (uint8 Col = 0; Col < NumCols; ++Col)
		{
			const FVector Loc = Origin + FVector(Col * CellSize, Row * CellSize, 0.f);
			AGameSlot* Slot = World->SpawnActor<AGameSlot>(GridClass, Loc, FRotator::ZeroRotator, Params);
			if (Slot)
			{
				GridActors.Add(Slot);
			}
		}
	}
}

void AGameGrid::InitializeSlotPositions()
{
	for (int32 Index = 0; Index < GridActors.Num(); ++Index)
	{
		if (!GridActors[Index])
		{
			continue;
		}

		const uint8 Row = static_cast<uint8>(Index / NumCols);
		const uint8 Col = static_cast<uint8>(Index % NumCols);
		GridActors[Index]->SetGridPosition(Row, Col);
	}
}

AGameSlot* AGameGrid::GetSlot(uint8 Row, uint8 Col) const
{
	if (Row >= NumRows || Col >= NumCols)
	{
		return nullptr;
	}

	const int32 Index = Row * NumCols + Col;
	return GridActors.IsValidIndex(Index) ? GridActors[Index] : nullptr;
}

AGameSlot* AGameGrid::GetSlotAtPosition(const FSGridPosition& Position) const
{
	return GetSlot(Position.Row, Position.Col);
}

AGameSlot* AGameGrid::FindSlot(const FSGridPosition& Position)
{
	if (!GameGridInstance)
	{
		return nullptr;
	}

	return GameGridInstance->GetSlotAtPosition(Position);
}
