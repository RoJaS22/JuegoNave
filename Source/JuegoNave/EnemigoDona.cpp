#include "EnemigoDona.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoDona::AEnemigoDona()
{
    PrimaryActorTick.bCanEverTick = true;

    // Inicialización manual de variables
    Velocidad = 400.0f;
    IndiceActual = 0;

    MallaDona = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaDona"));
    RootComponent = MallaDona;

    // Carga de la malla
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));
    if (MeshAsset.Succeeded())
    {
        MallaDona->SetStaticMesh(MeshAsset.Object);
    }
}

void AEnemigoDona::BeginPlay()
{
    Super::BeginPlay();

    // Definimos la ruta de la dona MANUALMENTE en coordenadas globales
    FVector Origen = GetActorLocation();
    PuntosGlobales.Add(Origen); // Punto inicial
    PuntosGlobales.Add(Origen + FVector(1000.f, 0.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(1000.f, 1000.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(0.f, 1000.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(0.f, 500.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(300.f, 500.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(300.f, 30.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(0.f, 30.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(0.f, 400.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(800.f, 400.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(800.f, 0.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(100.f, 0.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(50.f, 700.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(0.f, 100.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(1000.f, 90.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(1000.f, 800.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(100.f, 100.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(500.f, 100.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(500.f, 0.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(400.f, 0.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(200.f, 200.f, 0.f));
    PuntosGlobales.Add(Origen + FVector(700.f, 700.f, 0.f));
}

void AEnemigoDona::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (PuntosGlobales.Num() == 0) return;

    FVector UbicacionActual = GetActorLocation();
    FVector Objetivo = PuntosGlobales[IndiceActual];

    // Lógica de movimiento vectorial pura
    FVector Direccion = (Objetivo - UbicacionActual).GetSafeNormal();

    // Mover y Rotar
    SetActorLocation(UbicacionActual + (Direccion * Velocidad * DeltaTime));

    if (!Direccion.IsNearlyZero())
    {
        SetActorRotation(Direccion.Rotation());
    }

    // Distancia al punto
    if (FVector::Dist(UbicacionActual, Objetivo) < 50.0f)
    {
        IndiceActual = (IndiceActual + 1) % PuntosGlobales.Num();
    }
}