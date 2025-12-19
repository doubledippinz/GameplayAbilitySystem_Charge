

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChargeUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class CHARGE_API UChargeUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;

	
protected:
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet();
	
	
	
};
