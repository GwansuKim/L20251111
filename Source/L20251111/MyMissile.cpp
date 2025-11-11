// Fill out your copyright notice in the Description page of Project Settings.


#include "MyMissile.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"

// Sets default values
AMyMissile::AMyMissile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	RootComponent = Box;
	Box->SetBoxExtent(FVector(30.0f, 4.0f, 4.f));

	Missile = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Missile"));
	Missile->SetupAttachment(Box);
	Missile->SetRelativeRotation(FRotator(-90.f, 0, 0));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Missile(TEXT("/Script/Engine.StaticMesh'/Game/Misssile/Meshes/SM_Rocket.SM_Rocket'"));
	if (SM_Missile.Succeeded())
	{
		Missile->SetStaticMesh(SM_Missile.Object);
	}

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	ProjectileMovement->InitialSpeed = 200.f;
	ProjectileMovement->MaxSpeed = 200.f;
	ProjectileMovement->ProjectileGravityScale = 0;
}

// Called when the game starts or when spawned
void AMyMissile::BeginPlay()
{
	Super::BeginPlay();

	//SetLifeSpan(3.f);

	FLatentActionInfo Info;
	Info.ExecutionFunction = TEXT("Timeout");
	Info.CallbackTarget = this;
	Info.Linkage = 1;
	Info.UUID = 0;

	UKismetSystemLibrary::Delay(GetWorld(), 3.f, Info);

	//Delegate UE
	OnActorBeginOverlap.AddDynamic(this, &AMyMissile::ProcessActorBeginOverlap);
	//OnActorBeginOverlap.Remove(this, TEXT("ProcessActorBeginOverlap"));
}

// Called every frame
void AMyMissile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyMissile::Timeout()
{
	Destroy();
}

void AMyMissile::ProcessActorBeginOverlap(AActor* OverlapeedActor, AActor* OtherActor)
{
	UE_LOG(LogTemp, Warning, TEXT("ProcessActorBeginOverlap"));

	UGameplayStatics::ApplyDamage(OtherActor,
		10.f,
		UGameplayStatics::GetPlayerController(GetWorld(), 0),
		this,
		nullptr
	);

	Destroy();
}

