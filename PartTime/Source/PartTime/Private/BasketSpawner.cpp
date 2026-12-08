#include "BasketSpawner.h"
#include "PartTimeGameMode.h"
#include "Engine/World.h"

ABasketSpawner::ABasketSpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	// スポナーのルートコンポーネントを作成
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void ABasketSpawner::SpawnBasket()
{
	if(IsValid(CurrentBasket) || !BasketIDSquence.IsValidIndex(CurrentIndex))
	{
		if(!BasketIDSquence.IsValidIndex(CurrentIndex))
		{
			UE_LOG(LogTemp, Warning, TEXT("complete: %d"), CurrentIndex);
		}
		return;
	}

	UWorld* World = GetWorld();
	if(!World || !BasketClass)
	{
		return;
	}

	// 次に生成するバスケットのIDを取得
	FString NextBasketID = BasketIDSquence[CurrentIndex];
	CurrentIndex++;

	FTransform SpawnTransform = GetActorTransform();
	ABasketActor* NewBasket = World->SpawnActorDeferred<ABasketActor>(BasketClass, SpawnTransform, this);

	if(NewBasket)
	{
		NewBasket->BasketID = NextBasketID;
		NewBasket->FinishSpawning(SpawnTransform);

		CurrentBasket = NewBasket;

		// バスケットが破壊されたときに通知を受け取るためのデリゲートを登録
		CurrentBasket->OnDestroyed.AddDynamic(this, &ABasketSpawner::OnCurrentBasketDestroyed);

		if(APartTimeGameMode* GameMode = World->GetAuthGameMode<APartTimeGameMode>())
		{
			if(const TArray<int32>* FoundItemIDs = GameMode->ItemPatternDataMap.Find(NextBasketID))
			{
				TArray<FItemData> TargetItems;
				for(int32 ID : *FoundItemIDs)
				{
					if(const FItemData* Data = GameMode->ItemDataMap.Find(ID))
					{
						TargetItems.Add(*Data);
					}
					else 
					{
						TargetItems.Add(FItemData());
					}
				}
				NewBasket->SpawnItemsInBasket(TargetItems);
			}
		}
	}
}

void ABasketSpawner::OnCurrentBasketDestroyed(AActor* DestroyedActor)
{
	CurrentBasket = nullptr;

	// 次のバスケットを生成
	SpawnBasket();
}