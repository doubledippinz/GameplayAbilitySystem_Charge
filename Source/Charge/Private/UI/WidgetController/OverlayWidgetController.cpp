


#include "UI/WidgetController/OverlayWidgetController.h"

#include "AbilitySystem/ChargeAbilitySystemComponent.h"
#include "AbilitySystem/ChargeAttributeSet.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	const UChargeAttributeSet* ChargeAttributeSet = CastChecked<UChargeAttributeSet>(AttributeSet);

	OnHealthChanged.Broadcast(ChargeAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(ChargeAttributeSet->GetMaxHealth());
	OnManaChanged.Broadcast(ChargeAttributeSet->GetMana());
	OnMaxManaChanged.Broadcast(ChargeAttributeSet->GetMaxMana());	
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	const UChargeAttributeSet* ChargeAttributeSet = CastChecked<UChargeAttributeSet>(AttributeSet);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ChargeAttributeSet->GetHealthAttribute()).AddLambda(
	[this](const FOnAttributeChangeData& Data)
	{
		OnHealthChanged.Broadcast(Data.NewValue);
	}
	);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ChargeAttributeSet->GetMaxHealthAttribute()).AddLambda(
		[this](const FOnAttributeChangeData& Data)
		{
			OnMaxHealthChanged.Broadcast(Data.NewValue);
		}
		);

	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ChargeAttributeSet->GetManaAttribute()).AddLambda(
[this](const FOnAttributeChangeData& Data)
	{
		OnManaChanged.Broadcast(Data.NewValue);
	}
	);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ChargeAttributeSet->GetMaxManaAttribute()).AddLambda(
[this](const FOnAttributeChangeData& Data)
	{
		OnMaxManaChanged.Broadcast(Data.NewValue);
	}
	);
	

	Cast<UChargeAbilitySystemComponent>(AbilitySystemComponent)->EffectAssetTags.AddLambda(
		[this](const FGameplayTagContainer& AssetTags)
		{
			for (const FGameplayTag& Tag : AssetTags)
			{
				// For example, say that Tag = Message.HealthPotion
				// "Message.HealthPotion".MatchesTag("Message") will return True, "Message".MatchesTag("Message.HealthPotion") will return False
				FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
				if (Tag.MatchesTag(MessageTag))
				{
					const FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					MessageWidgetRowDelegate.Broadcast(*Row);
				}
			}
		}
	);
}

