// Fill out your copyright notice in the Description page of Project Settings.


#include "TransferBasketActor.h"
#include "Components/StaticMeshComponent.h"
#include "BasketActor.h"
#include "ItemActor.h"
#include "ItemZoneComponent.h"

// Sets default values
ATransferBasketActor::ATransferBasketActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	BasketMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BasketMesh"));
	SetRootComponent(BasketMesh);

	ItemZone = CreateDefaultSubobject<UItemZoneComponent>(TEXT("ItemZone"));
	ItemZone->SetupAttachment(BasketMesh);
}

FBasketCheckResult ATransferBasketActor::CheckBasketContents() const
{
	FBasketCheckResult Result;

	if(SourceBasket == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no SourceBasket"), *GetName());
		return Result;
	}

	// IDごとに予定された個数 - 実際の個数を数える
	TMap<int32, int32> CountDiff;
	for (int32 ID : SourceBasket->GetExpectedItemIDs())
	{
		CountDiff.FindOrAdd(ID)++;
	}

	for (const AItemActor* Item : ItemZone->GetItemsInZone())
	{
		if (Item)
		{
			CountDiff.FindOrAdd(Item->ItemID)--;
		}
	}

	for (const TPair<int32, int32>& Pair : CountDiff)
	{
		for (int32 i = 0; i < Pair.Value; ++i)
		{
			Result.MissingItemIDs.Add(Pair.Key);
		}
		for (int32 i = 0; i < -Pair.Value; ++i)
		{
			Result.ExtraItemIDs.Add(Pair.Key);
		}
	}

	// 足りない商品がなければ一致とみなす
	Result.bIsMatch = Result.MissingItemIDs.IsEmpty();
	return Result;
}

void ATransferBasketActor::ClearItemsInZone()
{
	for (AItemActor* Item : ItemZone->GetItemsInZone())
	{
		if (Item) { Item->Destroy(); }
	}
}

FBasketCheckResult ATransferBasketActor::SubmitBasket()
{
	const FBasketCheckResult Result = CheckBasketContents();
	if (!Result.bIsMatch || !IsValid(SourceBasket)) { return Result; }

	ClearItemsInZone();

	// かごを消す前に情報をコピーしておく
	const FString CompletedID = SourceBasket->BasketID;
	SourceBasket->Destroy();
	SourceBasket = nullptr;

	OnBasketCompleted.Broadcast(this, CompletedID);
	return Result;
}
