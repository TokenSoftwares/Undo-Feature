#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UnitBase.generated.h"

class AGameSlot;
class UStaticMeshComponent;

UCLASS()
class HW3_API AUnitBase : public AActor
{
	GENERATED_BODY()

public:
	AUnitBase();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Unit")
	void AssignToSlot(AGameSlot* NewSlot);

	UFUNCTION(BlueprintPure, Category = "Unit")
	AGameSlot* GetCurrentSlot() const { return CurrentSlot; }

	UFUNCTION(BlueprintCallable, Category = "Unit")
	void OnGridClicked();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Unit")
	bool bPlayerControlled = false;

protected:
	UFUNCTION()
	void HandleClicked(AActor* TouchedActor, FKey ButtonPressed);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Unit")
	TObjectPtr<AGameSlot> CurrentSlot;
};
