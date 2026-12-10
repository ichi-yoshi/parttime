#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemActor.h"
#include "Model/ItemDataModel.h"
#include "BasketActor.generated.h"

UCLASS()
class PARTTIME_API ABasketActor : public AActor
{
	GENERATED_BODY()

public:
	ABasketActor();

	// 10個分の配置オフセットを初期化する
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basket", meta = (ExposeOnSpawn = "true"))
	FString BasketID = TEXT("A");

	// アイテムのブループリントが格納されているフォルダのパス
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basket")
	FString ItemBlueprintFolder = TEXT("/Game/Asset/Syouhin");

	//// アイテムを配置するためのオフセット配列
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basket")
	//TArray<FVector> ItemSlotOffsets;

	// アイテムをバスケットにスポーンする
	UFUNCTION(BlueprintCallable, Category = "Basket")
	void SpawnItemsInBasket(const TArray<FItemData>& ItemsToSpawn);

	// バスケット内のアイテムをすべて削除する
	UFUNCTION(BlueprintCallable, Category = "Basket")
	void ClearBasket();

	// 移す先のかごが、商品IDリストを取得するため
	UFUNCTION(BlueprintPure, Category = "Basket")
	const TArray<int32>& GetExpectedItemIDs() const { return ExpectedItemIDs; }

	// DBのパターンから予定されている商品リストを設定する
	UFUNCTION(BlueprintCallable, Category = "Basket")
	void SetExpectedItemIDs(const TArray<int32>& ItemIDs);

	// (EndPlayとは、アクターがゲームワールドから削除されるときに呼ばれる関数です。)
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
	// バスケットのメッシュコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Basket")
	UStaticMeshComponent* BasketMesh;

	// アイテムを配置するためのスロットコンポーネントの配列
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Basket")
	TArray<USceneComponent*> ItemSlots;

	// DBのパターンから作った、予定されている商品IDリスト
	UPROPERTY(VisibleAnyWhere, BlueprintReadOnly, Category = "Basket")
	TArray<int32> ExpectedItemIDs;
private:
	// スポーンしたアイテムアクターのリスト
	UPROPERTY()
	TArray<AItemActor*> SpawnedItemActors;
};
