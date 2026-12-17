#include "ItemActor.h"
#include "Components/StaticMeshComponent.h"
#include "PartTimeGameMode.h"
#include "GameFramework/Pawn.h"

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

	// DBの耐久度を最大値として、耐久値を初期化する
	CurrentDurability = ItemData.Durability;
	bIsBroken = false;
}

void AItemActor::BeginPlay()
{
	Super::BeginPlay();
	Mesh->OnComponentHit.AddDynamic(this, &AItemActor::OnMeshHit);
}

void AItemActor::OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherCompo,
	FVector NormalImpulse, const FHitResult& Hit)
{
	// 床はゲームオーバーを優先し、耐久値処理はしない
	if (OtherActor && OtherActor->ActorHasTag(TEXT("Floor")))
	{
		NotifyDropped();
		return;
	}

	// 衝突による速度変化を求める。重さに関係なく比べる
	const float Mass = Mesh->GetMass();
	if (Mass <= KINDA_SMALL_NUMBER) { return; }
	const float DeltaSpeed = NormalImpulse.Size() / Mass;
	
	// 調整用ログ
	UE_LOG(LogTemp, Log, TEXT("%s hit %s Held=%d DeltaSpeed=%.1f"),
		*GetName(), *GetNameSafe(OtherActor), bIsHeld, DeltaSpeed);

	// プレイヤーとのぶつかりは無視する
	if (Cast<APawn>(OtherActor) != nullptr) { return; }

	// 耐久値が0なら処理しない
	if (bIsBroken) { return; }

	// 開始直後と、ダメージ直後は減らさない
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now < DamageGraceSeconds) { return; }
	if (Now - LastDamageTime < DamageCooldown) { return; }

	// 弱い衝突は無視する
	if (DeltaSpeed <= DamageThreshold) { return; }

	LastDamageTime = Now;
	ApplyImpactDamage((DeltaSpeed - DamageThreshold) * DamagePerSpeed);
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

float AItemActor::GetDurabilityRatio() const
{
	if (ItemData.Durability <= 0.0f) { return 1.0f; }
	return CurrentDurability / ItemData.Durability;
}

void AItemActor::ApplyImpactDamage(float Damage)
{
	// 0より下にしない
	CurrentDurability = FMath::Max(0.0f, CurrentDurability - Damage);
	OnDurabilityChanged.Broadcast(CurrentDurability, ItemData.Durability);

	if (CurrentDurability <= 0.0f)
	{
		bIsBroken = true;
		OnBroken.Broadcast();
	}
}