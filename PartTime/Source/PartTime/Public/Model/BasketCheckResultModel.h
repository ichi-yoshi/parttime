// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasketCheckResultModel.generated.h"

/**
 * かごの中身の判定結果
 */
USTRUCT(BlueprintType)
struct PARTTIME_API FBasketCheckResult
{
	GENERATED_BODY()

public:
	// DBのパターンと一致したか
	UPROPERTY(BlueprintReadOnly, Category = "Basket Check")
	bool bIsMatch = false;

	// 足りない商品のIDリスト。DBにあってかごにない
	UPROPERTY(BlueprintReadOnly, Category = "Basket Check")
	TArray<int32> MissingItemIDs;

	// 余分な商品のIDリスト。念のため
	UPROPERTY(BlueprintReadOnly, Category = "Basket Check")
	TArray<int32> ExtraItemIDs;

	// かご内の商品の残り耐久値の割合(0~1)。リザルトで使う予定
	UPROPERTY(BlueprintReadOnly, Category = "Basket Check")
	TArray<float> ItemDurabilityRatios;
};