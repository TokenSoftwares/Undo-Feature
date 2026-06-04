#include "MoveCommand.h"
#include "UnitBase.h"
#include "GameSlot.h"

MoveCommand::MoveCommand(AUnitBase* InUnit, AGameSlot* InFromSlot, AGameSlot* InToSlot)
	: Unit(InUnit)
	, FromSlot(InFromSlot)
	, ToSlot(InToSlot)
{
}

void MoveCommand::Execute()
{
	if (AUnitBase* UnitPtr = Unit.Get())
	{
		UnitPtr->AssignToSlot(ToSlot.Get());
	}
}

void MoveCommand::Revert()
{
	if (AUnitBase* UnitPtr = Unit.Get())
	{
		UnitPtr->AssignToSlot(FromSlot.Get());
	}
}
