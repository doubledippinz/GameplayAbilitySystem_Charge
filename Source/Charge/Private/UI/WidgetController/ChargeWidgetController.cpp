


#include "UI/WidgetController/ChargeWidgetController.h"

void UChargeWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	PlayerController = WCParams.PlayerController;
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

void UChargeWidgetController::BroadcastInitialValues()
{
}

void UChargeWidgetController::BindCallbacksToDependencies()
{
}
