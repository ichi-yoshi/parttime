#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Model/ItemDataModel.h"
#include "Model/ItemPatternModel.h"
#include "Model/BasketCheckResultModel.h"
#include "PartTimeGameMode.generated.h"

class AItemActor;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameOver);

class ATransferBasketActor;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOrderCompleted,
	ATransferBasketActor*, TransferBasket, const FString&, CompletedBasketID);

UCLASS()
class PARTTIME_API APartTimeGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	// ゲーム開始時に呼び出される関数
	virtual void BeginPlay() override;

	// データベースからアイテムデータをロードする関数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Database")
	TMap<int32, FItemData> ItemDataMap; // アイテムIDをキー、FItemDataを値とするマップ
	TMap<FString, TArray<int32>> ItemPatternDataMap; // バスケットIDをキー、FItemPatternDataを値とするマップ

	// 商品が床に落ちたときに商品から呼ばれる
	void NotifyItemDropped(AItemActor* DroppedItem);

	UFUNCTION(BlueprintPure, Category = "GameOver")
	bool IsGameOver() const { return bIsGameOver; }

	UPROPERTY(BlueprintAssignable, Category = "GameOver")
	FOnGameOver OnGameOver;

	void NotifyBasketCompleted(ATransferBasketActor* TransferBasket, const FBasketCheckResult& Result);
	UPROPERTY(BlueprintAssignable, Category = "Order")
	FOnOrderCompleted OnOrderCompleted;

private:
	// 一度ゲームオーバーになったら、以降の通知は無視する
	bool bIsGameOver = false;

	// 開始直後、商品の落下判定をしない秒数
	UPROPERTY(EditAnywhere, Category = "GameOver", meta = (AllowPrivateAccess = true))
	float DropCheckGraceSeconds = 1.0f;

	// 次のバスケットをスポナーに生成させて、設定する
	void SpawnNextBasket(ATransferBasketActor* TransferBasket);
};
