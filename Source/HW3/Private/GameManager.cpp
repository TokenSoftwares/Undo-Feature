#include "GameManager.h"
#include "Commands/MoveCommand.h"
#include "EngineUtils.h"
#include "GameGrid.h"
#include "GameSlot.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UnitBase.h"

AGameManager* AGameManager::GameManagerInstance = nullptr;

AGameManager::AGameManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AGameManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GameManagerInstance == this)
	{
		GameManagerInstance = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AGameManager::BeginPlay()
{
	Super::BeginPlay();

	GameManagerInstance = this;

	if (!GameGrid)
	{
		GameGrid = AGameGrid::GetGameGrid();
	}

	if (!PlayerUnit)
	{
		for (TActorIterator<AUnitBase> It(GetWorld()); It; ++It)
		{
			if (It->bPlayerControlled)
			{
				PlayerUnit = *It;
				break;
			}
		}
	}

	if (PlayerUnit && GameGrid)
	{
		if (AGameSlot* StartSlot = GameGrid->GetSlot(PlayerStartPosition.Row, PlayerStartPosition.Col))
		{
			PlayerUnit->AssignToSlot(StartSlot);
		}
	}
}

void AGameManager::RegisterPlayerUnit(AUnitBase* Unit)
{
	if (Unit && Unit->bPlayerControlled)
	{
		PlayerUnit = Unit;
	}
}

void AGameManager::OnUnitClicked(AUnitBase* Unit)
{
	if (!Unit || !Unit->bPlayerControlled)
	{
		return;
	}

	ClearSlotHighlights();
	SelectedUnit = Unit;

	if (AGameSlot* Slot = Unit->GetCurrentSlot())
	{
		Slot->SetState(EGridState::GS_Selected);
	}
}

void AGameManager::OnSlotClicked(AGameSlot* Slot)
{
	if (!Slot)
	{
		return;
	}

	if (!SelectedUnit)
	{
		SelectedUnit = PlayerUnit;
	}

	if (!SelectedUnit)
	{
		return;
	}

	if (TryMoveUnitToSlot(SelectedUnit, Slot))
	{
		SelectedUnit = nullptr;
		ClearSlotHighlights();
	}
}

bool AGameManager::TryMoveUnitToSlot(AUnitBase* Unit, AGameSlot* TargetSlot)
{
	if (!Unit || !TargetSlot)
	{
		return false;
	}

	if (TargetSlot->IsOccupied() && TargetSlot->GetOccupyingUnit() != Unit)
	{
		return false;
	}

	AGameSlot* FromSlot = Unit->GetCurrentSlot();
	if (!FromSlot || FromSlot == TargetSlot)
	{
		return false;
	}

	TSharedPtr<MoveCommand> MoveCmd = MakeShared<MoveCommand>(Unit, FromSlot, TargetSlot);
	MoveCmd->Execute();
	CommandPool.Add(MoveCmd);

	return true;
}

bool AGameManager::UndoLastMove()
{
	if (CommandPool.Num() == 0)
	{
		UKismetSystemLibrary::PrintString(this, TEXT("False"), true, true, FLinearColor::Red, 2.f);
		return false;
	}

	TSharedPtr<Command> LastCommand = CommandPool.Pop();
	LastCommand->Revert();

	SelectedUnit = nullptr;
	ClearSlotHighlights();

	UKismetSystemLibrary::PrintString(this, TEXT("True"), true, true, FLinearColor::Green, 2.f);
	return true;
}

void AGameManager::ClearSlotHighlights()
{
	if (!GameGrid)
	{
		GameGrid = AGameGrid::GetGameGrid();
	}

	if (!GameGrid)
	{
		return;
	}

	for (AGameSlot* Slot : GameGrid->GridActors)
	{
		if (Slot && Slot->GetGridState() != EGridState::GS_Default)
		{
			Slot->SetState(EGridState::GS_Default);
		}
	}
}
