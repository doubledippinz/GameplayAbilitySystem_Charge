


#include "Player/ChargePlayerState.h"

#include "AbilitySystem/ChargeAbilitySystemComponent.h"
#include "AbilitySystem/ChargeAttributeSet.h"

AChargePlayerState::AChargePlayerState()
{
	SetNetUpdateFrequency(100.f);

	AbilitySystemComponent = CreateDefaultSubobject<UChargeAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	AttributeSet = CreateDefaultSubobject<UChargeAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AChargePlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
