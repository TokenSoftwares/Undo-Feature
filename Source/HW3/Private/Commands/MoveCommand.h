#pragma once

#include "Command.h"

class AUnitBase;
class AGameSlot;

class MoveCommand : public Command
{
public:
	MoveCommand(AUnitBase* InUnit, AGameSlot* InFromSlot, AGameSlot* InToSlot);

	virtual void Execute() override;
	virtual void Revert() override;

private:
	TWeakObjectPtr<AUnitBase> Unit;
	TWeakObjectPtr<AGameSlot> FromSlot;
	TWeakObjectPtr<AGameSlot> ToSlot;
};
