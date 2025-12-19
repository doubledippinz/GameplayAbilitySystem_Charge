


#include "UI/Widget/ChargeUserWidget.h"

void UChargeUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
