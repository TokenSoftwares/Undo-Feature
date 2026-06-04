#include "GameSlot.h"
#include "UnitBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AGameSlot::AGameSlot()
{
	PrimaryActorTick.bCanEverTick = false;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComponent;
	BoxComponent->SetBoxExtent(FVector(70.f, 70.f, 15.f));
	BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxComponent->SetCollisionObjectType(ECC_WorldDynamic);
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Block);
	BoxComponent->SetHiddenInGame(true);

	PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMesh"));
	PlaneMesh->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMesh.Succeeded())
	{
		PlaneMesh->SetStaticMesh(CubeMesh.Object);
		PlaneMesh->SetRelativeScale3D(FVector(1.35f, 1.35f, 0.12f));
	}

	PlaneMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PlaneMesh->SetCollisionObjectType(ECC_WorldDynamic);
	PlaneMesh->SetCollisionResponseToAllChannels(ECR_Block);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GridMat(TEXT("/Game/Materials/MAT_GridSlot.MAT_GridSlot"));
	if (GridMat.Succeeded())
	{
		PlaneMesh->SetMaterial(0, GridMat.Object);
	}
	else
	{
		static ConstructorHelpers::FObjectFinder<UMaterial> BaseMat(
			TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
		if (BaseMat.Succeeded())
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMat.Object, GetTransientPackage());
			if (MID)
			{
				MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.12f, 0.12f, 0.2f));
				PlaneMesh->SetMaterial(0, MID);
			}
		}
	}

	SetState(EGridState::GS_Default);
}

void AGameSlot::BeginPlay()
{
	Super::BeginPlay();
	SetState(EGridState::GS_Default);
}

void AGameSlot::SetState(EGridState NewState)
{
	GridState = NewState;
	ApplyVisualState();
}

void AGameSlot::SetGridPosition(uint8 Row, uint8 Col)
{
	GridPosition.Row = Row;
	GridPosition.Col = Col;
}

void AGameSlot::SetOccupyingUnit(AUnitBase* Unit)
{
	OccupyingUnit = Unit;
}

void AGameSlot::ApplyVisualState()
{
	if (!PlaneMesh)
	{
		return;
	}

	FLinearColor Color = FLinearColor(0.15f, 0.15f, 0.2f);
	switch (GridState)
	{
	case EGridState::GS_Highlight:
		Color = FLinearColor(0.1f, 0.85f, 0.2f);
		break;
	case EGridState::GS_Selected:
		Color = FLinearColor(1.f, 0.85f, 0.1f);
		break;
	default:
		break;
	}

	const int32 MaterialCount = PlaneMesh->GetNumMaterials();
	for (int32 Index = 0; Index < MaterialCount; ++Index)
	{
		UMaterialInstanceDynamic* MID = PlaneMesh->CreateAndSetMaterialInstanceDynamic(Index);
		if (MID)
		{
			MID->SetVectorParameterValue(TEXT("BaseColor"), Color);
			MID->SetVectorParameterValue(TEXT("Color"), Color);
		}
	}
}
