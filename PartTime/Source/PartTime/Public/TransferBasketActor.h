// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Model/BasketCheckResultModel.h"
#include "TransferBasketActor.generated.h"

class ABasketActor;
class UItemZoneComponent;
class UStaticMeshComponent;

// 一致してかごを片付け終わったときの通知。BPでも受け取れるようにDynamic
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBasketCompoleted,
	ATransferBasketActor*, TransferBasket, const FString&, CompletedBasketID);

/**
 * 商品を移すためのかご。範囲内の商品と、元のかごのDBパターンを比べる
 */
UCLASS()
class PARTTIME_API ATransferBasketActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATransferBasketActor();

	// 比較元のかご
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Basket")
	TObjectPtr<ABasketActor> SourceBasket = nullptr;

	// 範囲内の商品とDBのパターンを比べる
	UFUNCTION(BlueprintCallable, Category = "Basket")
	FBasketCheckResult CheckBasketContents() const;

	// 範囲内の商品をすべて消す
	UFUNCTION(BlueprintCallable, Category = "Basket")
	void ClearItemsInZone();

	// 判定し、一致していれば中身と元のかごを消して通知する
	UFUNCTION(BlueprintCallable, Category = "Basket")
	FBasketCheckResult SubmitBasket();

	// 元のかごを設定する。スポーンしたときに呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Basket")
	void SetSourceBasket(ABasketActor* NewBasket) { SourceBasket = NewBasket; }

	UPROPERTY(BlueprintAssignable, Category = "Basket")
	FOnBasketCompoleted OnBasketCompleted;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Basket")
	TObjectPtr<UStaticMeshComponent> BasketMesh;
	
	// 判定範囲。C++で必ずつける
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Basket")
	TObjectPtr<UItemZoneComponent> ItemZone;
};
