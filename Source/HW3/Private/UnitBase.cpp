#include "UnitBase.h"
#include "GameSlot.h"
#include "GameManager.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AUnitBase::AUnitBase()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComponent->SetCollisionObjectType(ECC_WorldDynamic);
	MeshComponent->SetCollisionResponseToAllChannels(ECR_Block);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMeshAsset.Succeeded())
	{
		MeshComponent->SetStaticMesh(CubeMeshAsset.Object);
		MeshComponent->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.8f));
	}

}

void AUnitBase::BeginPlay()
{
	Super::BeginPlay();

	if (MeshComponent)
	{
		if (UMaterial* BaseMat = LoadObject<UMaterial>(
			nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
		{
			UMaterialInstanceDynamic* MID = UMaterialInstanceDynamic::Create(BaseMat, this);
			MID->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.f, 0.35f, 0.05f));
			MeshComponent->SetMaterial(0, MID);
		}
	}

	OnClicked.AddDynamic(this, &AUnitBase::HandleClicked);

	if (bPlayerControlled)
	{
		if (AGameManager* Manager = AGameManager::GetGameManager())
		{
			Manager->RegisterPlayerUnit(this);
		}
	}
}

void AUnitBase::AssignToSlot(AGameSlot* NewSlot)
{
	if (CurrentSlot)
	{
		CurrentSlot->SetOccupyingUnit(nullptr);
		if (CurrentSlot->GetGridState() != EGridState::GS_Default)
		{
			CurrentSlot->SetState(EGridState::GS_Default);
		}
	}

	CurrentSlot = NewSlot;

	if (!CurrentSlot)
	{
		return;
	}

	CurrentSlot->SetOccupyingUnit(this);
	SetActorLocation(CurrentSlot->GetActorLocation() + FVector(0.f, 0.f, 70.f));
}

void AUnitBase::OnGridClicked()
{
	if (AGameManager* Manager = AGameManager::GetGameManager())
	{
		Manager->OnUnitClicked(this);
	}
}

void AUnitBase::HandleClicked(AActor* TouchedActor, FKey ButtonPressed)
{
	OnGridClicked();
}
