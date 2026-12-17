// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Model/ItemDataModel.h"
#include "ItemActor.generated.h"

class UStaticMeshComponent;

// 耐久値が変わったときの通知用デリゲート
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemDurabilityChanged, float, CurrentDurability, float, MaxDurability);
// 耐久値が0になったとき
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnItemBroken);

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

	// 耐久値が変わったときに呼ばれる
	UPROPERTY(BlueprintAssignable, Category = "Item|Durability")
	FOnItemDurabilityChanged OnDurabilityChanged;

	// 耐久値が0になったときに呼ばれる
	UPROPERTY(BlueprintAssignable, Category = "Item|Durability")
	FOnItemBroken OnBroken;

	// 現在の耐久値を取得する
	UFUNCTION(BlueprintPure, Category = "Item|Durability")
	float GetCurrentDurability() const { return CurrentDurability; }

	// 残り耐久値の割合(0~1)
	UFUNCTION(BlueprintPure, Category = "Item|Durability")
	float GetDurabilityRatio() const;

	// 耐久値が0か
	UFUNCTION(BlueprintPure, Category = "Item|Durability")
	bool IsBroken() const { return bIsBroken; }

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
	
	// 現在の耐久値。最大値はDBから
	UPROPERTY(VisibleAnywhere, Category = "Item|Durability")
	float CurrentDurability = 0.0f;

	// 耐久値が0になったか
	bool bIsBroken = false;

	// これ以下の速度での衝突はダメージにしない
	UPROPERTY(EditAnywhere, Category = "Item|Durability")
	float DamageThreshold = 160.0f;

	// 閾値を超えた速度1cm/sあたりのダメージ
	UPROPERTY(EditAnywhere, Category = "Item|Durability")
	float DamagePerSpeed = 0.5f;

	// ダメージを受けてから次のダメージを受けるまでの秒数。連続ダメージを防ぐ
	UPROPERTY(EditAnywhere, Category = "Item|Durability")
	float DamageCooldown = 0.1f;

	// ゲーム開始直後にダメージを受けない秒数。生成直後の衝突を無視するため
	UPROPERTY(EditAnywhere, Category = "Item|Durability")
	float DamageGraceSeconds = 1.0f;

	// 最後にダメージを受けた時間
	float LastDamageTime = -1000.0f;

	// 耐久値を減らして通知する
	void ApplyImpactDamage(float Damage);
};
