#include "ItemActor.h"
#include "Components/StaticMeshComponent.h"
#include "PartTimeGameMode.h"

AItemActor::AItemActor()
{
	PrimaryActorTick.bCanEverTick = false;

	// メッシュをルートにする。物理で動いたときにアクターの位置も一緒に動くように
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	// 物理シミュレーションを有効にし、商品用コリジョンプリセットを使う
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("Item"));

	// キャラクターが段差として商品に乗らないようにする
	Mesh->CanCharacterStepUpOn = ECB_No;

	// 物理移動時のぶつかりをHitイベントとして受け取る
	Mesh->SetNotifyRigidBodyCollision(true);
}

void AItemActor::ApplyItemData_Implementation(const FItemData& NewData)
{
	ItemData = NewData;
}

void AItemActor::BeginPlay()
{
	Super::BeginPlay();
	Mesh->OnComponentHit.AddDynamic(this, &AItemActor::OnMeshHit);
}

void AItemActor::OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherCompo,
	FVector NormalImpulse, const FHitResult& Hit)
{
	// 掴んでいるときは判定しない
	if (bIsHeld) { return; }

	// 床タグがついたアクターとのぶつかり
	if (OtherActor && OtherActor->ActorHasTag(TEXT("Floor")))
	{
		NotifyDropped();
	}
}

void AItemActor::FellOutOfWorld(const UDamageType& DmgType)
{
	NotifyDropped();
	Super::FellOutOfWorld(DmgType);
}

void AItemActor::NotifyDropped()
{
	if (APartTimeGameMode* GameMode = GetWorld()->GetAuthGameMode<APartTimeGameMode>())
	{
		GameMode->NotifyItemDropped(this);
	}
}
