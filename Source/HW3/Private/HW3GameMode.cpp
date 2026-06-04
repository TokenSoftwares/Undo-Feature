#include "HW3GameMode.h"
#include "GameGrid.h"
#include "GameManager.h"
#include "GameSlot.h"
#include "LabCameraPawn.h"
#include "TBPlayerController.h"
#include "UnitBase.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/KismetMathLibrary.h"
#include "TimerManager.h"

AHW3GameMode::AHW3GameMode()
{
	PlayerControllerClass = ATBPlayerController::StaticClass();
	DefaultPawnClass = ALabCameraPawn::StaticClass();
}

void AHW3GameMode::StartPlay()
{
	Super::StartPlay();
	SetupPlaySession();
}

void AHW3GameMode::SetupPlaySession()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (TActorIterator<AGameSlot> It(World); It; ++It)
	{
		It->Destroy();
	}
	for (TActorIterator<AGameGrid> It(World); It; ++It)
	{
		It->Destroy();
	}
	for (TActorIterator<AGameManager> It(World); It; ++It)
	{
		It->Destroy();
	}
	for (TActorIterator<AUnitBase> It(World); It; ++It)
	{
		It->Destroy();
	}

	FVector GridOrigin(0.f, 0.f, 300.f);
	for (TActorIterator<APlayerStart> It(World); It; ++It)
	{
		GridOrigin = It->GetActorLocation() + FVector(0.f, 0.f, 50.f);
		break;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AGameGrid* Grid = World->SpawnActor<AGameGrid>(AGameGrid::StaticClass(), GridOrigin, FRotator::ZeroRotator, Params);
	if (!Grid)
	{
		return;
	}

	const FVector GridOriginCopy = GridOrigin;
	FTimerHandle SetupTimer;
	World->GetTimerManager().SetTimer(
		SetupTimer,
		[this, World, Grid, GridOriginCopy, Params]()
		{
			if (!IsValid(Grid) || Grid->GridActors.Num() == 0)
			{
				return;
			}

			AGameManager* Manager = World->SpawnActor<AGameManager>(
				AGameManager::StaticClass(), GridOriginCopy, FRotator::ZeroRotator, Params);
			if (!Manager)
			{
				return;
			}

			Manager->GameGrid = Grid;

			AUnitBase* Unit = World->SpawnActor<AUnitBase>(
				AUnitBase::StaticClass(), GridOriginCopy, FRotator::ZeroRotator, Params);
			if (!Unit)
			{
				return;
			}

			Unit->bPlayerControlled = true;
			Manager->PlayerUnit = Unit;
			Manager->RegisterPlayerUnit(Unit);

			if (AGameSlot* StartSlot = Grid->GetSlot(0, 0))
			{
				Unit->AssignToSlot(StartSlot);
			}

			AimCameraAtGrid(Grid, GridOriginCopy);
		},
		0.2f,
		false);
}

void AHW3GameMode::AimCameraAtGrid(const AGameGrid* Grid, const FVector& GridOrigin) const
{
	if (!Grid)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float W = Grid->NumCols * Grid->CellSize;
	const float H = Grid->NumRows * Grid->CellSize;
	const FVector Center = GridOrigin + FVector(W * 0.5f, H * 0.5f, 40.f);

	const float ViewDistance = FMath::Max(W, H) * 1.15f;
	const FVector CamPos = Center + FVector(-ViewDistance * 0.45f, -ViewDistance * 0.75f, ViewDistance * 0.95f);

	FRotator CamRot = UKismetMathLibrary::FindLookAtRotation(CamPos, Center);
	CamRot.Roll = 0.f;

	if (APlayerController* PC = World->GetFirstPlayerController())
	{
		if (APawn* Pawn = PC->GetPawn())
		{
			Pawn->SetActorLocationAndRotation(CamPos, CamRot);
		}
		PC->SetControlRotation(CamRot);
	}
}
