#include "BasketActor.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "ItemZoneComponent.h"

ABasketActor::ABasketActor()
{
	PrimaryActorTick.bCanEverTick = false;

	// バスケットメッシュを作成し、ルートコンポーネントとして設定する
	BasketMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BasketMesh"));
	SetRootComponent(BasketMesh);

	// 初期配置のオフセットを設定する
	ItemSlots.Reserve(10);
	for(int32 i = 0; i < 10; ++i)
	{
		// スロットコンポーネントを作成し、バスケットメッシュにアタッチする
		FName SlotName = *FString::Printf(TEXT("Slot_%d"), i + 1);
		USceneComponent* SlotComp = CreateDefaultSubobject<USceneComponent>(SlotName);
		SlotComp->SetupAttachment(BasketMesh);

		// 初期配置（2列×5行）
		float OffsetX = (i % 5 - 2) * 10.0f;
		float OffsetY = (i / 5 - 0.5f) * 15.0f;
		SlotComp->SetRelativeLocation(FVector(OffsetX, OffsetY, 5.0f));

		// スロットコンポーネントを配列に追加
		ItemSlots.Add(SlotComp);
	}
}

void ABasketActor::ClearBasket() 
{
	// 既存のアイテムをすべて削除する
	for(AItemActor* ItemActor : SpawnedItemActors)
	{
		if(ItemActor)
		{
			ItemActor->Destroy();
		}
	}
	SpawnedItemActors.Empty();
}

void ABasketActor::SpawnItemsInBasket(const TArray<FItemData>& ItemsToSpawn) 
{
	// まず既存のアイテムをクリアする
	ClearBasket();

	UWorld* World = GetWorld();
	if(!World) { return; }

	for(int32 Index = 0; Index < ItemsToSpawn.Num(); ++Index)
	{
		// 配列の範囲外をチェック
		const FItemData& Data = ItemsToSpawn[Index];

		if(Data.ID <= 0) 
		{
			continue; // 無効なIDの場合はスキップ
		}

		// DBの ItemName ("apple" など) からBPパスを自動生成
		// 例: "/Game/Asset/Syouhin/BP_Item_apple.BP_Item_apple_C"
		FString AssetName = FString::Printf(TEXT("BP_Item_%s"), *Data.ItemName);
		FString ClassPath = FString::Printf(TEXT("%s/%s.%s_C"), *ItemBlueprintFolder, *AssetName, *AssetName);

		// クラスを動的にロード
		UClass* LoadedClass = StaticLoadClass(AItemActor::StaticClass(), nullptr, *ClassPath);
		if(!LoadedClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("No class found: %s (ItemID: %d)"), *ClassPath, Data.ID);
			continue;
		}

		// スロットの位置を基準にスポーンする
		FTransform SpawnTransform;
		if(ItemSlots.IsValidIndex(Index) && ItemSlots[Index])
		{
			// スロットの位置を基準にスポーンする
			SpawnTransform = ItemSlots[Index]->GetComponentTransform();
		}
		else
		{
			// スロットが存在しない場合はバスケットの位置を基準にスポーンする
			SpawnTransform = GetActorTransform();
		}

		// スポーンパラメータを設定
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;

		// アイテムをスポーン
		AItemActor* SpawnedItem = World->SpawnActor<AItemActor>(LoadedClass, SpawnTransform, SpawnParams);
		if(SpawnedItem)
		{
			SpawnedItem->ItemID = Data.ID;		// アイテムIDを設定
			SpawnedItem->ApplyItemData(Data);	// アイテムデータを適用
			SpawnedItem->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);	// バスケットにアタッチ
			SpawnedItemActors.Add(SpawnedItem);	// スポーンしたアイテムをリストに追加
		}
	}
}

void ABasketActor::SetExpectedItemIDs(const TArray<int32>& ItemIDs)
{
	ExpectedItemIDs.Reset();

	for (int32 ID : ItemIDs)
	{
		// 0は空き枠
		if (ID > 0)
		{
			ExpectedItemIDs.Add(ID);
		}
	}
}

FBasketCheckResult ABasketActor::CheckBasketContents() const
{
	FBasketCheckResult Result;

	// 判定ボックスを検索して取得する(BPでもC++で付けても見つかるように)
	const UItemZoneComponent* Zone = FindComponentByClass<UItemZoneComponent>();
	if (Zone == nullptr)
	{
		// なかったときの警告ログ
		UE_LOG(LogTemp, Warning, TEXT("Basket %s has no ItemZoneComponent"), *BasketID);
		return Result;
	}

	// IDごとに 予定された個数 ー 実際の個数 を数える。正なら足りない・0なら一致
	TMap<int32, int32> CountDiff;
	for (int32 ID : ExpectedItemIDs)
	{
		CountDiff.FindOrAdd(ID)++;// 予定された個数を足す
	}

	for (const AItemActor* Item : Zone->GetItemsInZone())
	{
		if (Item) { CountDiff.FindOrAdd(Item->ItemID)--; }// 実際の個数を引く
	}

	// 残った数から、足りない商品IDを追加する
	for (const TPair<int32, int32>& Pair : CountDiff)
	{
		for (int32 i = 0; i < Pair.Value; ++i)
		{
			Result.MissingItemIDs.Add(Pair.Key);
		}

		// 余分な商品のID
		for (int32 i = 0; i < -Pair.Value; ++i)
		{
			Result.ExtraItemIDs.Add(Pair.Key);
		}
	}

	// リストが空なら一致
	Result.bIsMatch = Result.MissingItemIDs.IsEmpty();
	return Result;
}