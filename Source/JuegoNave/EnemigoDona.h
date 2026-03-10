#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemigoDona.generated.h"

UCLASS()
class JUEGONAVE_API AEnemigoDona : public AActor
{
    GENERATED_BODY()

public:
    AEnemigoDona();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    class UStaticMeshComponent* MallaDona;

    TArray<FVector> PuntosGlobales;
    float Velocidad;
    int32 IndiceActual;
};