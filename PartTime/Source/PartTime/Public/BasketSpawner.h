#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BasketActor.h"
#include "BasketSpawner.generated.h"

UCLASS()
class PARTTIME_API ABasketSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	ABasketSpawner();

	//レベルに置いたスポナーの位置にバスケットを生成する
	//詳細パネルでIDを設定することで、生成するバスケットの種類を変更できる
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BasketSpawner")
	TArray<FString> BasketIDSquence;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "BasketSpawner")
	TSubclassOf<ABasketActor> BasketClass;

	UFUNCTION(BlueprintCallable, Category = "BasketSpawner")
	void SpawnBasket();

protected:
	UFUNCTION()
	void OnCurrentBasketDestroyed(AActor* DestroyedActor);

private:
	int32 CurrentIndex = 0;

	UPROPERTY()
	ABasketActor* CurrentBasket = nullptr;
};
