#include "TBPlayerController.h"
#include "EngineUtils.h"
#include "GameManager.h"
#include "GameSlot.h"
#include "UnitBase.h"

ATBPlayerController::ATBPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}

void ATBPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameOnly InputMode;
	InputMode.SetConsumeCaptureMouseDown(false);
	SetInputMode(InputMode);

	RefreshGameManager();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 6.f, FColor::White, TEXT("LMB: select unit / move. Backspace: undo."));
	}
}

void ATBPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent)
	{
		InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ATBPlayerController::OnLeftMouseClick);
		InputComponent->BindKey(EKeys::BackSpace, IE_Pressed, this, &ATBPlayerController::OnBackspacePressed);
	}
}

bool ATBPlayerController::PickUnderCursor(FHitResult& OutHit) const
{
	FVector Origin;
	FVector Direction;
	if (!DeprojectMousePositionToWorld(Origin, Direction))
	{
		return false;
	}

	const FVector End = Origin + Direction * 100000.f;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(GridPick), true, GetPawn());

	TArray<FHitResult> Hits;
	const ECollisionChannel Channels[] = {ECC_Visibility, ECC_WorldDynamic, ECC_WorldStatic};

	for (ECollisionChannel Channel : Channels)
	{
		TArray<FHitResult> ChannelHits;
		if (GetWorld()->LineTraceMultiByChannel(ChannelHits, Origin, End, Channel, QueryParams))
		{
			Hits.Append(ChannelHits);
		}
	}

	Hits.Sort([](const FHitResult& A, const FHitResult& B) { return A.Distance < B.Distance; });

	for (const FHitResult& Hit : Hits)
	{
		if (Cast<AUnitBase>(Hit.GetActor()) || Cast<AGameSlot>(Hit.GetActor()))
		{
			OutHit = Hit;
			return true;
		}
	}

	return false;
}

void ATBPlayerController::RefreshGameManager()
{
	GameManager = AGameManager::GetGameManager();
	if (!GameManager)
	{
		for (TActorIterator<AGameManager> It(GetWorld()); It; ++It)
		{
			GameManager = *It;
			break;
		}
	}
}

void ATBPlayerController::OnLeftMouseClick()
{
	RefreshGameManager();
	if (!GameManager)
	{
		return;
	}

	FVector Origin;
	FVector Direction;
	if (!DeprojectMousePositionToWorld(Origin, Direction))
	{
		return;
	}

	const FVector End = Origin + Direction * 100000.f;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(GridPick), true, GetPawn());

	TArray<FHitResult> Hits;
	const ECollisionChannel Channels[] = {ECC_Visibility, ECC_WorldDynamic, ECC_WorldStatic};

	for (ECollisionChannel Channel : Channels)
	{
		TArray<FHitResult> ChannelHits;
		if (GetWorld()->LineTraceMultiByChannel(ChannelHits, Origin, End, Channel, QueryParams))
		{
			Hits.Append(ChannelHits);
		}
	}

	Hits.Sort([](const FHitResult& A, const FHitResult& B) { return A.Distance < B.Distance; });

	AUnitBase* HitUnit = nullptr;
	AGameSlot* HitSlot = nullptr;

	for (const FHitResult& Hit : Hits)
	{
		if (!HitUnit)
		{
			HitUnit = Cast<AUnitBase>(Hit.GetActor());
		}
		if (!HitSlot)
		{
			HitSlot = Cast<AGameSlot>(Hit.GetActor());
		}
	}

	if (HitUnit)
	{
		GameManager->OnUnitClicked(HitUnit);
		return;
	}

	if (HitSlot)
	{
		GameManager->OnSlotClicked(HitSlot);
	}
}

void ATBPlayerController::OnBackspacePressed()
{
	RefreshGameManager();

	if (GameManager)
	{
		GameManager->UndoLastMove();
	}
}
