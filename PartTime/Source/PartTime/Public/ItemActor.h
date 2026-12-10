// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Model/ItemDataModel.h"
#include "ItemActor.generated.h"

class UStaticMeshComponent;

UCLASS()
class PARTTIME_API AItemActor : public AActor
{
	GENERATED_BODY()
public:
	AItemActor();// コンストラクタ

	// エディタで指定したアイテムIDに基づいて、データベースから取得したアイテムデータを適用するための関数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 ItemID = 0;	// アイテムのIDを指定するためのプロパティ

	// データベースから取得したアイテムデータを適用するための関数
	UFUNCTION(BlueprintNativeEvent,Category="Item")
	void ApplyItemData(const FItemData& NewData);	// BlueprintNativeEventを使用して、Blueprintでオーバーライド可能にする
	virtual void ApplyItemData_Implementation(const FItemData& NewData);

	// アイテムデータを保持するためのプロパティ
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	FItemData ItemData;	// データベースから取得したアイテムデータを保持するためのプロパティ



	// 掴まれているか設定。GrabberComponentが掴む・離すときに呼ぶ
	void SetHeld(bool bNewHeld) { bIsHeld = bNewHeld; }

	// 掴まれているか
	UFUNCTION(BlueprintPure, Category = "Item")
	bool IsHeld() const { return bIsHeld; }

protected:
	virtual void BeginPlay() override;

	// KillZより下に落ちた時に呼ばれる。床をすり抜けたとき用
	virtual void FellOutOfWorld(const UDamageType& DmgType) override;

private:
	// 商品の見た目・物理・コリジョンを担当するメッシュ(ルートコンポーネント)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaticMeshComponent> Mesh = nullptr;

	// プレイヤーに掴まれているか。カゴ判定で掴み中の商品を除くために使用
	bool bIsHeld = false;

	// メッシュが何かにぶつかったときに呼ばれる
	UFUNCTION()
	void OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherCompo,
		FVector NormalImpulse, const FHitResult& Hit);

	// 床に落ちたことをGameModeに伝える
	void NotifyDropped();
};
