#include "BasketSpawner.h"
#include "PartTimeGameMode.h"
#include "Engine/World.h"

ABasketSpawner::ABasketSpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	// スポナーのルートコンポーネントを作成
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

ABasketActor* ABasketSpawner::SpawnBasket()
{
	// 前のかごが残っている
	if (IsValid(CurrentBasket)) { return nullptr; }

	// 順番リストを最後まで出し終えた
	if (!BasketIDSquence.IsValidIndex(CurrentIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("complete: %d"), CurrentIndex);
		return nullptr;
	}

	UWorld* World = GetWorld();
	if(!World || !BasketClass) { return nullptr; }

	APartTimeGameMode* GameMode = World->GetAuthGameMode<APartTimeGameMode>();
	if (!GameMode) { return nullptr; }

	// 次に生成するバスケットのIDを取得
	const FString NextBasketID = BasketIDSquence[CurrentIndex];
	CurrentIndex++;

	const TArray<int32>* FoundItemIDs = GameMode->ItemPatternDataMap.Find(NextBasketID);
	if (!FoundItemIDs)
	{
		UE_LOG(LogTemp, Warning, TEXT("No pattern for BasketID: %s"), *NextBasketID);
		return nullptr;
	}

	const FTransform SpawnTransform = GetActorTransform();
	ABasketActor* NewBasket = World->SpawnActorDeferred<ABasketActor>(BasketClass, SpawnTransform, this);
	if (!NewBasket) { return nullptr; }

	NewBasket->BasketID = NextBasketID;
	NewBasket->FinishSpawning(SpawnTransform);
	CurrentBasket = NewBasket;

	NewBasket->SetExpectedItemIDs(*FoundItemIDs);

	TArray<FItemData> TargetItems;
	for (int32 ID : *FoundItemIDs)
	{
		if (const FItemData* Data = GameMode->ItemDataMap.Find(ID))
		{
			TargetItems.Add(*Data);
		}
		else
		{
			TargetItems.Add(FItemData());
		}
	}
	NewBasket->SpawnItemsInBasket(TargetItems);

	return NewBasket;
}