// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/ChargeCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/ChargeAbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/ChargePlayerController.h"
#include "Player/ChargePlayerState.h"
#include "UI/HUD/ChargeHUD.h"

AChargeCharacter::AChargeCharacter()
{
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0, 400.f, 0);
	GetCharacterMovement()->bConstrainToPlane = false;
	GetCharacterMovement()->bSnapToPlaneAtStart = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(GetMesh(), FName("Head"));
	Camera->bUsePawnControlRotation = true;

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AChargeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ViewTrace();
}

// Init ability actor info
void AChargeCharacter::InitAbilityActorInfo()
{
	AChargePlayerState* ChargePlayerState = GetPlayerState<AChargePlayerState>();
	check(ChargePlayerState);
	ChargePlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(ChargePlayerState, this);
	Cast<UChargeAbilitySystemComponent>(ChargePlayerState->GetAbilitySystemComponent())->AbilityActorInfoSet();
	AbilitySystemComponent = ChargePlayerState->GetAbilitySystemComponent();
	AttributeSet = ChargePlayerState->GetAttributeSet();

	if (AChargePlayerController* ChargePlayerController = Cast<AChargePlayerController>(GetController()))
	{
		if (AChargeHUD* ChargeHUD = Cast<AChargeHUD>(ChargePlayerController->GetHUD()))
		{
			ChargeHUD->InitOverlay(ChargePlayerController, ChargePlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
	InitializePrimaryAttributes();
}
void AChargeCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	// Init ability actor info for the Server
	InitAbilityActorInfo();

}
void AChargeCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	// Init ability actor info for the Client
	InitAbilityActorInfo();
}

void AChargeCharacter::ViewTrace()
{
	FVector Start = Camera->GetComponentLocation();
	FVector ForwardVector = Camera->GetForwardVector();
	FVector End = Start + (ForwardVector * 5000.f);

	FHitResult HitResult;
	FCollisionQueryParams TraceParams(FName(TEXT("ViewTrace")), false, this);
	TraceParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECC_Visibility,
		TraceParams
	);

	// Store previous actor
	LastActor = ThisActor;

	// Convert hit actor to interface
	AActor* HitActor = bHit ? HitResult.GetActor() : nullptr;
	ThisActor = HitActor ? TScriptInterface<ITargetInterface>(HitActor) : nullptr;

	// Highlight / Unhighlight logic
	if (!LastActor) 
	{
		if (ThisActor)
		{
			ThisActor->HighlightActor();
		}
	}
	else 
	{
		if (!ThisActor)
		{
			LastActor->UnHighlightActor();
		}
		else
		{
			if (LastActor != ThisActor)
			{
				LastActor->UnHighlightActor();
				ThisActor->HighlightActor();
			}
		}
	}

	// Debug
	//DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 0.0f, 0, 1.0f);
}



