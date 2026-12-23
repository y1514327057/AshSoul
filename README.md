# AshSoul：代码与动画系统复习笔记

整理日期：2026-12-23。

这是一份对照当前项目学习的笔记，重点是“一个功能如何从输入走到画面”，再解释教程为什么提前拆出基类、接口和配置资产。

依据：当前保存的 C++、项目配置、蓝图资源中的类与引用信息，以及本项目已经讨论过的装备蓝图流程。蓝图内部的完整执行连线、未保存资产和运行结果，仍需在 Unreal 编辑器中核对；文末单独记录当前尚未补齐的部分。

## 复习目录

- [1. 先看整个项目在做什么](#overview)
- [2. 角色、PlayerState 与 GAS 初始化](#characters)
- [3. Enhanced Input：从按键到能力](#input)
- [4. GameplayTag 与 AbilitySpec](#tags)
- [5. DataAsset 与能力授予](#startup)
- [6. 武器登记、装备、插槽与动画事件](#weapons)
- [7. 动画为什么拆成这么多层](#animation)
- [8. 速度、状态机、混合空间与蒙太奇](#blending)
- [9. 本项目用到的 UE C++ 基础](#cpp)
- [10. 按现象排查问题](#debugging)
- [11. 当前代码的预留部分与待核对项](#unfinished)
- [12. VS Code 与编译数据库备忘](#vscode)
- [13. 复习顺序与自测题](#review)

<a id="overview"></a>

## 1. 先看整个项目在做什么

项目当前的重点是第三人称角色、能力输入、初始能力授予、武器生成与装备，以及空手/持武器动画。

- 本地编辑器日志记录的引擎版本：UE 5.8.4。
- 工程模块：`AshSoul`；主要依赖 GAS、GameplayTags、GameplayTasks、Enhanced Input。
- 默认地图：`/Game/MyGame/Level/LevelDefault`。
- 默认 GameMode：`/Game/MyGame/BP_Ash_GameMode`。
- 当前代码中的角色最大步行速度：`500.f`；相机弹簧臂长度：`400.f`。

先记住这条功能主线：

```mermaid
flowchart LR
    A[按下装备键] --> B[Enhanced Input]
    B --> C[Controller 转交输入 Tag]
    C --> D[ASC 查找并激活能力]
    D --> E[GA_Equip 装备流程]
    E --> F[武器挂接与战斗状态更新]
    F --> G[动画蓝图读取状态]
    G --> H[选择动画层并混合姿势]
```

| 想复习什么 | 优先打开的代码或资源 |
| --- | --- |
| 输入绑定与移动方向 | [Ash_Controller.cpp](Source/AshSoul/Private/Controller/Ash_Controller.cpp) |
| 通用输入绑定模板 | [AshInputComponent.h](Source/AshSoul/Public/Component/AshInputComponent.h) |
| 角色何时初始化 GAS | [Ash_PlayerCharacter.cpp](Source/AshSoul/Private/Character/Ash_PlayerCharacter.cpp) |
| 初始能力如何授予 | [StartUpAbilityData.cpp](Source/AshSoul/Private/DataAssets/StartUpAbilityData.cpp)、[StartUpAbility_PlayerData.cpp](Source/AshSoul/Private/DataAssets/StartUpAbility_PlayerData.cpp) |
| 输入 Tag 如何找到能力 | [Ash_AbilitySystemComponent.cpp](Source/AshSoul/Private/AshGameplayAbility/Ash_AbilitySystemComponent.cpp) |
| 武器如何登记和查询 | [PawnCombatComponent.cpp](Source/AshSoul/Private/Component/PawnCombatComponent.cpp) |
| 玩家武器子类与新建类型文件 | [Weapon_Player.h](Source/AshSoul/Public/Weapon/Weapon_Player.h)、[AshStructTypes.h](Source/AshSoul/Public/AshTypes/AshStructTypes.h) |
| 动画速度、待机状态如何产生 | [AshBaseAnimInstance.cpp](Source/AshSoul/Private/AnimInstance/AshBaseAnimInstance.cpp)、[AshPlayerAnimInstance.cpp](Source/AshSoul/Private/AnimInstance/Player/AshPlayerAnimInstance.cpp) |
| 武器动画层如何读取主动画实例 | [AshPlayerLinkedAnimLayer.cpp](Source/AshSoul/Private/AnimInstance/Player/AshPlayerLinkedAnimLayer.cpp) |

<a id="characters"></a>

## 2. 角色、PlayerState 与 GAS 初始化

### 2.1 对象各自负责什么

| 对象 | 当前职责 |
| --- | --- |
| `AAsh_Controller` | 接收本地输入，把移动交给 Pawn，把能力输入交给 ASC |
| `AAsh_BaseCharacter` | 玩家和敌人的公共入口，声明查询 ASC、属性集和战斗组件的函数 |
| `AAsh_PlayerCharacter` | 摄像机、移动设置、玩家战斗组件，以及玩家 GAS 初始化 |
| `AAsh_PlayerState` | 持有玩家 ASC，并声明玩家属性集引用 |
| `AAsh_EnemyCharacter` | 自己创建 ASC 和属性集 |
| `UAsh_AbilitySystemComponent` | 保存角色获得的能力，并根据输入 Tag 请求激活 |

`IAbilitySystemInterface` 提供统一查询入口：调用方可以通过 `GetAbilitySystemComponent()` 取得 ASC，具体存放位置由角色实现决定。

### 2.2 玩家与敌人的 ASC 放在不同位置

```text
玩家 Character.GetAbilitySystemComponent()
    → 玩家 PlayerState
    → PlayerState 持有的 ASC

敌人 Character.GetAbilitySystemComponent()
    → 敌人自己持有的 ASC
```

玩家把 ASC 放在 PlayerState 上，便于在更换 Pawn 时沿用能力系统；敌人通常可以让能力系统跟随自身角色的生命周期。项目是否真正保留能力、如何处理重生时重复授予，仍取决于后续代码。[ASC 与属性集官方说明](https://dev.epicgames.com/documentation/unreal-engine/gameplay-ability-system-component-and-gameplay-attributes-in-unreal-engine)

### 2.3 OwnerActor 与 AvatarActor

当前代码调用：

```cpp
// 玩家：Owner 是 PlayerState，Avatar 是当前角色。
ASC->InitAbilityActorInfo(GetPlayerState(), this);

// 敌人：Owner 和 Avatar 都是敌人自己。
AbilitySystemComponent->InitAbilityActorInfo(this, this);
```

| 名称 | 复习时这样理解 |
| --- | --- |
| `OwnerActor` | GAS 所属的逻辑对象 |
| `AvatarActor` | 当前代表这个能力系统执行动作的角色 |

因此玩家能力中，要取实际角色应看 `CurrentActorInfo->AvatarActor`。`AbilitySpec.SourceObject` 又是另一个概念，用于记录能力的来源。

### 2.4 不同初始化函数的时机

| 函数 | 本项目中的用途 |
| --- | --- |
| 构造函数 | 用 `CreateDefaultSubobject` 创建组件、设置默认值；此时还不能依赖运行时 Controller/PlayerState 都已就绪 |
| `PossessedBy` | 服务器接管角色时，初始化玩家 ASC，再读取 DataAsset 授予能力 |
| `OnRep_PlayerState` | 客户端收到 PlayerState 后，建立 ASC 与当前角色的 ActorInfo |
| `SetupInputComponent` | 建立本地输入映射和回调 |
| `BeginPlay` | 角色进入世界后的初始化；敌人目前在这里初始化 ActorInfo |
| `NativeInitializeAnimation` | 初始化动画实例的角色和移动组件引用；实例重建时可能再次执行 |

玩家的能力授予路径：

```text
PossessedBy
→ 检查 ASC 有效且 HasAuthority()
→ InitAbilityActorInfo
→ 检查 CharacterStartUpData 已配置
→ LoadSynchronous()
→ GiveToAbilitySystemComponent()
```

目前玩家 ASC 使用 `Mixed`，敌人 ASC 使用 `Minimal` 的 GameplayEffect 复制模式。它们不会让普通 C++ 成员变量自动获得网络复制能力。

<a id="input"></a>

## 3. Enhanced Input：从按键到能力

### 3.1 三类配置分别保存什么

| 名称 | 内容 | 本项目中的例子 |
| --- | --- | --- |
| Input Action | 一个输入动作及其值类型 | `IA_ASH_Move`、`IA_ASH_Look`、`IA_Equip` |
| Input Mapping Context | 哪个按键/设备输入触发哪个动作 | `IMC_Ash_Input` |
| `UInputConfigData` | Input Action 与业务 Tag 的对应关系 | `DA_Input`，包含 `NativeInputActions` 和 `AbilityInputActions` |

`DefaultInput.ini` 把默认输入组件配置为 `/Script/AshSoul.AshInputComponent`。只创建了自定义组件类，还需要确保实际输入组件使用它，`CastChecked<UAshInputComponent>` 才能成立。

### 3.2 普通移动输入

```text
输入设备 → IMC → IA_ASH_Move
→ BindNativeInputAction
→ Controller.Input_Move
→ 根据控制器 Yaw 计算前方、右方
→ Pawn.AddMovementInput
```

`Input_Move` 只取控制器的水平朝向，忽略 Pitch，使角色沿地面移动。输入值是 `FVector2D`，Y 对应前后，X 对应左右。

### 3.3 能力输入

```text
输入设备 → IMC → IA_Equip
→ BindAbilityInputAction
→ Started 触发 AbilityInputPressed(InputTag)
→ 从当前 Pawn 找到 ASC
→ ASC.AbilityInputTagPressed(InputTag)
→ 遍历 GetActivatableAbilities()
→ HasTagExact(InputTag)
→ TryActivateAbility(Spec.Handle)
```

当前保存的 `DA_Input` 与 `DA_StartUp_Player` 都使用 `Player.Ability.Equip.Sword` 作为装备输入的匹配 Tag。两边必须一致。一个 Tag 可以被本项目当作输入键使用，它的用途由代码决定。

### 3.4 输入触发事件

| 事件 | 常见用途 | 当前绑定 |
| --- | --- | --- |
| `Started` | 动作开始时调用 | 能力按下 |
| `Triggered` | 满足动作触发条件时调用 | Move、Look；实际频率取决于 Trigger 配置 |
| `Completed` | 动作完成时调用 | 能力释放回调 |
| `Canceled` | 输入在达到完成条件前被取消 | 当前通用绑定模板未绑定 |

复习时要区分“绑定了回调”和“回调已经实现”。当前 Controller 的 `AbilityInputReleased` 还是空函数；详见待完成项。

<a id="tags"></a>

## 4. GameplayTag 与 AbilitySpec

### 4.1 项目中的几类 Tag

| Tag | 当前用途 |
| --- | --- |
| `Input.Move`、`Input.Look`、`Input.Jump` | 原生输入动作的查找标识 |
| `Player.Ability.Equip.Sword` | 装备能力标识；当前也用来关联装备输入与 AbilitySpec |
| `Player.Ability.Unequip.Sword` | 已声明的卸剑能力标识，具体功能仍需实现 |
| `Player.Weapon.Sword` | 武器字典的键，以及当前装备武器的状态值 |
| `WeaponsEquipment.Equip` | 装备时序中的 Gameplay Event 标识 |
| `WeaponsEquipment.Unequip` | 已声明的卸下事件标识 |
| `Window.Combo` | 配置文件中登记的 Tag；仅登记并不代表连击功能已经实现 |

C++ 中用 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 声明、`UE_DEFINE_GAMEPLAY_TAG` 定义原生 Tag。也可以通过 GameplayTags 配置登记 Tag。

### 4.2 同一个 Tag 类型，可以存放在不同地方

| 存放位置 | 意义 |
| --- | --- |
| `FAshInputActionConfig.InputTag` | 用这个标签识别输入动作 |
| `FGameplayAbilitySpec` 的动态来源标签容器 | 给已授予的能力记录输入匹配标签 |
| `PawnCombatComponent.CurrentEquippedWeaponTag` | 一个普通成员变量，记录当前装备武器 |
| ASC 自身拥有的 GameplayTags | 供 GAS 的状态、条件和阻挡等逻辑查询 |
| Gameplay Event 的 EventTag | 标识一次发送给能力系统的事件 |

把 `CurrentEquippedWeaponTag` 设置成剑，只改变战斗组件的这个变量；动画图可以直接读取它。它与 ASC 自身拥有的标签是不同的存储位置。

### 4.3 Valid、精确匹配、层级匹配

- `IsValid()` / 蓝图 `Is Gameplay Tag Valid`：判断 Tag 是否非空。有效 Tag 不等于存在对应武器对象。
- `HasTagExact()`：只接受完全相同的标签。本项目用它匹配能力输入。
- 层级匹配：用于按父标签查询一组子标签；需要调用具有层级匹配语义的接口。

例如：给能力记录 `Player.Ability.Equip.Sword`，用 `HasTagExact(Player.Ability.Equip)` 不会命中。

### 4.4 AbilitySpec 是什么

`UGameplayAbility` 定义能力行为；`FGameplayAbilitySpec` 记录“这个 ASC 获得了哪项能力，以及它的运行信息”。

```cpp
FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
AbilitySpec.SourceObject = ASCToGive->GetAvatarActor();
AbilitySpec.Level = ApplyLevel;
AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);
ASCToGive->GiveAbility(AbilitySpec);
```

| 字段/操作 | 本项目中的含义 |
| --- | --- |
| `AbilityToGrant` | 要授予的能力类 |
| `Level` | 这份能力的等级 |
| `SourceObject` | 记录来源对象；当前设置为 Avatar 角色 |
| 动态来源 Tag | 记录输入与能力的匹配关系 |
| `Handle` | 授予后用于激活、查找和移除该份能力的标识 |

当前启动数据代码已经使用 `GetDynamicSpecSourceTags()`；ASC 输入代码还读取旧的 `DynamicAbilityTags`。本地 UE 5.8 的 getter 返回的就是这个容器，两处目前指向同一份数据。旧成员已标记弃用，后续可以统一为 getter。[AbilitySpec 官方说明](https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/GameplayAbilities/FGameplayAbilitySpec)

<a id="startup"></a>

## 5. DataAsset 与能力授予

### 5.1 把“流程”和“配置”分开

| 类 | 保存的数据/职责 |
| --- | --- |
| `UStartUpAbilityData` | 通用的 `StartAbilities`、`ReactAbilities`，以及批量授予逻辑 |
| `UStartUpAbility_PlayerData` | 额外保存玩家的 `InputTag + AbilityToGrant` 列表 |
| `DA_StartUp_Player` | 编辑器中创建的实际配置资产，保存具体能力类选择 |

父类负责通用能力；子类先调用 `Super::GiveToAbilitySystemComponent()`，再授予玩家专属、带输入标签的能力。

### 5.2 GiveAbility 与 TryActivateAbility

```text
GiveAbility：让 ASC 获得这项能力
TryActivateAbility：请求这项能力开始执行
EndAbility：结束本次执行
ClearAbility：从 ASC 移除这份已授予的能力
```

“已经获得能力”和“当前正在执行能力”是两种状态。能力执行完毕需要正确结束，否则可能影响下一次激活或其他能力的运行。[Gameplay Ability 官方说明](https://dev.epicgames.com/documentation/unreal-engine/using-gameplay-abilities-in-unreal-engine)

### 5.3 项目自定义的激活类型

`EAshAbilityType` 是本项目自己的枚举，其效果来自 `UAsh_GameplayAbility` 中的实现。

| 类型 | 当前实现 |
| --- | --- |
| `OnTrigger` | 授予时不自动启动，等待输入或其他逻辑显式激活 |
| `OnGiven` | `OnGiveAbility` 中请求立即激活；`EndAbility` 后调用 `ClearAbility` 移除 |

`GA_SpawnWeapon` 的保存资源配置使用 `OnGiven`。它适合承担初始武器生成这类授予后执行的工作。

### 5.4 软引用并不等于异步加载

`CharacterStartUpData` 使用 `TSoftObjectPtr<UStartUpAbilityData>` 保存资产路径。

- `IsNull()`：是否没有设置目标路径。
- `IsValid()`：目标对象当前是否已加载且有效。
- `LoadSynchronous()`：需要时同步加载，再取得对象；加载可能阻塞当前线程。

因此，配置了资产但尚未加载时，不能仅凭 `IsValid() == false` 判定“没有配置”。本项目使用的加载方式是同步加载。

<a id="weapons"></a>

## 6. 武器登记、装备、插槽与动画事件

### 6.1 CombatComponent 管理什么

```cpp
TMap<FGameplayTag, TObjectPtr<AWeapon>> CharacterCarriedWeaponMap;
FGameplayTag CurrentEquippedWeaponTag;
```

- `RegisterSpawnedWeapon()`：把已经生成的武器登记进字典；可选择同时标记为当前装备。
- `GetCharacterCarriedWeaponByTag()`：根据 Tag 查找携带的武器。
- `GetCharacterCurrentEquippedWeapon()`：先读当前装备 Tag，再去字典查询对象。

要区分三个状态：武器 Actor 已生成、武器已登记、武器当前已装备。登记函数自身不负责生成 Actor，也不负责完成挂接动画。

组件通过 `UPROPERTY(Transient)` 保存字典：引用可被 UE 跟踪，但该字段不作为常规持久化数据保存；`Transient` 不代表它会自动网络复制。

### 6.2 本项目的两个插槽

| 用途 | 蓝图使用的插槽名 | 建立时可选择的父骨骼 |
| --- | --- | --- |
| 右手持剑 | `hand_r_Weapon` | `hand_r` |
| 背部收剑 | `weapon_back` | `spine_03` 等合适的躯干骨骼 |

插槽名来自当前装备/生成武器资源；父骨骼列是重建时的选择建议，具体以当前骨架树为准。当前保存的 `UE4_Mannequin_CCC` 资源中也能找到这两个插槽名称。

换骨架后，需要在网格当前关联的骨架上核对插槽。用实际剑模型作预览，调整剑柄与手掌、剑身与背部的位置。偏移值取决于骨架、模型原点和动画，没有适用于所有骨架的固定数值。

`Attach Actor To Component` 中要检查：Target 是武器 Actor，Parent 是角色的 Skeletal Mesh，Socket Name 与插槽一致。截图中的装备节点对位置、旋转使用 `Snap to Target`，缩放使用 `Keep World`。

### 6.3 装备流程中的动画事件

结合已保存资源和已有蓝图截图，可以按下列顺序复习；具体执行连线仍需在编辑器中确认：

```text
初始能力：生成 BP_Sword → 登记 Player.Weapon.Sword → 挂到 weapon_back

装备能力：播放装备 Montage
→ 在拔剑的合适时刻触发 AnimNotify
→ 发送 WeaponsEquipment.Equip 事件
→ WaitGameplayEvent 收到事件
→ 把剑挂到 hand_r_Weapon
→ 设置 CurrentEquippedWeaponTag = Player.Weapon.Sword
→ 动画图根据状态进入持武器分支
```

资源定位：`GA_SpawnWeapon_Player`、`GA_Equip`、`AN_SendGameplayEvent`、`AM_Unarmed_Equip_Over_Shoulder_Montage`。

事件用于把换手时机对齐到动画中的某一帧。修改装备 Tag 负责记录状态，挂接负责改变武器位置，动画层链接负责选择动作实现，三者需要各自接通。

### 6.4 新增的玩家武器子类

当前新增了 `AWeapon_Player : public AWeapon`。父类已经提供 Mesh 和碰撞盒；子类目前只有构造函数、`BeginPlay` 和 `Tick` 的模板实现，尚未加入玩家武器的独有数据或行为。

这又是一处教程提前建立扩展入口的例子：先分出玩家武器类型，后续再填具体功能。当前子类开启了 Tick，但函数内只有父类调用；是否需要每帧更新，应根据后续实际逻辑决定。

<a id="animation"></a>

## 7. 动画为什么拆成这么多层

教程提前组织了多武器架构。复习时，先分别理解“C++ 继承”“接口约定”“运行时链接”。

### 7.1 当前两条继承分支

下图实线表示父类到子类。蓝图父类关系根据当前保存资源的元数据核对。

```mermaid
flowchart TD
    A[UAnimInstance] --> B[UAshBaseAnimInstance]
    B --> C[UAshCharacterAnimInstance]
    C --> D[UAshPlayerAnimInstance]
    D --> E[ABP_Player]
    B --> F[UAshPlayerLinkedAnimLayer]
    F --> G[MasterAnimLayer_Player]
    G --> H[AnimLayer_Player_Sword]
```

| 层 | 现在的职责 |
| --- | --- |
| `UAshBaseAnimInstance` | 缓存角色和移动组件，计算平面速度与加速状态 |
| `UAshCharacterAnimInstance` | 当前为空，属于教程预留的扩展层 |
| `UAshPlayerAnimInstance` | 缓存玩家引用，维护进入放松待机的计时 |
| `ABP_Player` | 主动画蓝图，组织空手状态机、持武器分支与最终混合 |
| `UAshPlayerLinkedAnimLayer` | 武器动画层的公共 C++ 基类，提供访问主动画实例的函数 |
| `MasterAnimLayer_Player` | 动画层公共蓝图，实现 `ALI_Player` 定义的层 |
| `AnimLayer_Player_Sword` | 剑的动画层子蓝图，提供具体武器动画配置 |

### 7.2 ALI 定义约定，动画蓝图提供实现

`ALI_Player` 中定义了 `ArmedLocomotion`。接口约定层名称和输入输出，实际姿势由实现这个层的动画蓝图提供。

主动画蓝图负责决定“何时使用持武器分支”；具体武器层负责提供“拿这种武器时怎么移动”。后续增加斧、枪等动作时，可以替换武器层，继续复用主图的整体组织。[Linked Anim Layers 官方说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-blueprint-linking-in-unreal-engine)

```text
ABP_Player 读取装备状态
→ 选择 ArmedLocomotion
→ 取得当前链接层提供的持武器姿势
→ 与其他姿势混合
→ 输出到角色骨骼网格
```

外部动画蓝图实现的层需要通过 `Instance Class` 默认配置，或者运行时的 `Link Anim Class Layers` 接通。仅创建接口、子蓝图或设置装备 Tag，都不能自动完成这一步。

### 7.3 继承不会让不同实例共享同一份变量

主动画实例和 Linked Layer 实例是不同对象。即使有共同父类，它们各自持有自己的成员数据。

当前武器层通过下面的函数取得主动画实例：

```cpp
UAshPlayerAnimInstance*
UAshPlayerLinkedAnimLayer::GetAshPlayerLinkedAnimLayer() const
{
    return Cast<UAshPlayerAnimInstance>(
        GetOwningComponent()->GetAnimInstance());
}
```

这里 `GetOwningComponent()` 得到所属 Skeletal Mesh，`GetAnimInstance()` 取得其主动画实例，再转换成项目的玩家动画类。

注意实际返回类型是 `UAshPlayerAnimInstance*`。函数名目前叫 `GetAshPlayerLinkedAnimLayer`，读代码时应记成“取得主玩家动画实例”；未来若重命名为 `GetMainPlayerAnimInstance`，需要同步修复蓝图调用。

### 7.4 动画图读取装备状态的路径

```text
OwningPlayer
→ PlayerCombatComponent
→ CurrentEquippedWeaponTag
→ Is Gameplay Tag Valid
→ Blend Poses by Bool
```

初始化必须赋值到实际读取的字段：

```cpp
OwningPlayer = Cast<AAsh_PlayerCharacter>(OwningCharacter);
```

曾经把转换结果又写回 `OwningCharacter`，会让 `OwningPlayer` 保持为空，导致图中无法读到装备状态。这是排查长属性路径时最先检查的一类问题。

### 7.5 线程安全标记与 Property Access

`NativeThreadSafeUpdateAnimation` 涉及动画的线程安全更新路径。`BlueprintThreadSafe` 是向编译器声明函数可用于相应上下文，不能把任意 UObject 访问自动变为安全操作。

复习时关注数据何时从游戏线程采样、动画线程读取的是否是适当缓存，以及 Property Access 的调用时机。当前代码里直接读取角色和移动组件的部分，后续扩展时应按 UE 动画线程模型核对。

<a id="blending"></a>

## 8. 速度、状态机、混合空间与蒙太奇

### 8.1 先分清这些工具

| 工具 | 控制依据 | 本项目中的理解方式 |
| --- | --- | --- |
| 状态机 | 状态与过渡条件 | 普通待机、移动、放松待机之间的转换 |
| Blend Space 1D | 一个连续参数 | 用速度混合站立、走路、跑步 |
| 普通 Blend Space | 最多两个轴的参数 | 例如速度和方向；也可以只用其中一个轴 |
| Blend Poses by Bool | 布尔条件 | 空手姿势与持武器姿势之间切换并过渡 |
| Layered Blend per Bone | 骨骼过滤或混合配置 | 把某种上半身动作与下半身移动组合 |
| Montage | 按需要播放的一段动作流程 | 本项目的装备动作 |
| Linked Anim Layer | 当前链接的层实现 | 取得具体武器对应的移动姿势 |

### 8.2 当前动画变量怎么算

```cpp
GroundSpeed = OwningCharacter->GetVelocity().Size2D();
bIsMoving =
    OwningMovementComponent->GetCurrentAcceleration().Size2D() > 0.f;
```

- `Size2D()` 忽略 Z，得到水平面长度。
- `GroundSpeed` 表示实际平面速度，可作为移动混合空间的输入。
- 当前 `bIsMoving` 按加速度判断，更接近“是否有驱动移动的加速状态”。它与 `GroundSpeed > 0` 的结果可能不同，例如松键后的制动阶段。
- 玩家动画类在 `bIsMoving` 为真时清零 `IdleTime`；否则累加时间，达到默认 `5.f` 秒后设置 `bShouldRelaxed`。

### 8.3 1D 混合空间的例子

“1D”指只有一个输入轴。下面数值用于帮助理解，不代表当前资源的采样点配置：

| Speed 轴位置 | 放入的动画 |
| ---: | --- |
| 0 | 站立 |
| 200 | 走路 |
| 500 | 跑步 |

输入速度位于两个样本之间时，混合空间计算它们的权重并输出混合姿势。速度本身仍由角色移动系统决定；修改混合空间的轴最大值，不会改变 `MaxWalkSpeed`。[Blend Spaces 官方说明](https://dev.epicgames.com/documentation/en-us/unreal-engine/blend-spaces-in-unreal-engine)

```text
CharacterMovement 产生实际速度
→ 动画实例计算 GroundSpeed
→ Blend Space 的 Speed 输入
→ 输出当前移动姿势
```

当前磁盘上的 `Animations/BS/BS_Player` 是普通 `BlendSpace` 类型。剑层资源引用了 `BlendSpace1D` 类型的 `BS_Default_Locomotion_Sword`；这份被引用资产尚未在当前磁盘文件中找到，见待核对项。资源名前缀 `BS_` 只是一种命名习惯，具体类型应以资产属性为准。

### 8.4 Socket、Slot、Notify 的区别

| 名称 | 作用 | 装备剑的例子 |
| --- | --- | --- |
| Socket（插槽） | 定义骨骼附近的挂接位置与朝向 | `hand_r_Weapon`、`weapon_back` |
| Slot（动画槽） | 在动画图中为 Montage 姿势提供接入位置 | Montage 要经过对应 Slot 并接到有效的输出流程 |
| AnimNotify（动画通知） | 在动画时间轴的指定时刻触发行为 | 拔剑时发送装备事件 |

换骨架时除了插槽，还要检查动画兼容性、重定向以及 `Layered Blend per Bone` 的骨骼过滤设置。

<a id="cpp"></a>

## 9. 本项目用到的 UE C++ 基础

### 9.1 类、对象与资产引用

| 写法 | 表达的意思 | 项目例子 |
| --- | --- | --- |
| `TSubclassOf<T>` | 指向某种派生类，用于选择“使用哪个类” | `AbilityToGrant` |
| `TSoftClassPtr<T>` | 按路径记录类，支持按需加载 | 本项目后续可用于需要延迟加载的类配置 |
| `UPROPERTY() TObjectPtr<T>` | UE 可跟踪的对象字段引用 | 组件、配置对象、武器引用 |
| `TSoftObjectPtr<T>` | 保存对象/资产路径，支持按需加载 | `CharacterStartUpData` |
| `TWeakObjectPtr<T>` | 不保持目标存活的观察/缓存引用 | 能力中缓存玩家角色和控制器 |

`TObjectPtr` 字段要按 UE 的反射与 GC 规则声明；仅使用这种类型而未被正确跟踪，不等于自动解决对象生命周期问题。弱引用使用前检查 `IsValid()`。[Object Pointers 官方说明](https://dev.epicgames.com/documentation/unreal-engine/object-pointers-in-unreal-engine?lang=en-US)

### 9.2 常用反射标记

| 标记 | 本项目中的用途 |
| --- | --- |
| `UCLASS` / `USTRUCT` / `UENUM` | 将类型接入 UE 反射系统 |
| `GENERATED_BODY()` | 接入 UHT 生成的反射代码 |
| `UPROPERTY` | 声明 UE 能识别的字段；具体编辑、序列化、复制行为还取决于标记 |
| `EditDefaultsOnly` | 允许在默认配置中编辑 |
| `VisibleAnywhere` | 可查看，但不能直接通过对应属性编辑器修改其值 |
| `BlueprintReadOnly` / `BlueprintReadWrite` | 控制蓝图对属性的读写入口，与 C++ 的 `private/public` 是两套规则 |
| `BlueprintCallable` | 暴露可从蓝图调用的函数 |
| `BlueprintPure` | 暴露纯函数节点，不表示函数不耗时，也不自动保证线程安全 |
| `AllowPrivateAccess` | 允许指定的私有属性按反射标记暴露给蓝图 |
| `Transient` | 排除字段的常规持久化保存 |
| `ASHSOUL_API` | 本模块类型/符号的导出导入宏 |

头文件中的 `*.generated.h` 应放在该文件其他 `#include` 的后面。前置声明用于减少不必要的头文件依赖；需要访问完整类型定义时，再包含对应头文件。

`meta=(Categories="...")` 主要影响 Tag 属性在编辑器中的筛选。当前若字段筛选为 `InputTag`，而实际 Tag 是 `Input.*` 或 `Player.Ability.*`，下拉选择异常时应核对筛选条件。

### 9.3 模板、转换与检查

| 写法 | 什么时候理解它 |
| --- | --- |
| `template<class T>` | 让公共组件按需要取得具体 Pawn 或 Controller 类型 |
| `static_assert` | 编译时约束模板参数，例如必须是 APawn 派生类 |
| `Cast<T>` | 运行时尝试转换，结果可能为空 |
| `CastChecked<T>` | 对“类型一定正确”的约束进行检查 |
| `check` / `checkf` | 表达开发期应成立的条件；`checkf` 可以附带错误说明 |
| `Super::函数()` | 执行父类同名实现，保留上层初始化和行为 |
| `override` | 让编译器检查当前函数确实覆盖父类虚函数 |

继承复用代码，组件组合职责，接口统一入口。创建一个公共基类，并不等于它在当前阶段必须已有大量功能；教程中的空层可以先记为“后续扩展入口”。

### 9.4 Build.cs 与 Target.cs

- `AshSoul.Build.cs`：声明当前模块依赖哪些 UE 模块。
- `AshSoul.Target.cs`：游戏构建目标。
- `AshSoulEditor.Target.cs`：编辑器构建目标。
- `Development Editor` / `AshSoulEditor Development`：日常在编辑器里开发的构建组合。
- 代码提示解析、真实编译、游戏运行，是三种不同的验证；某一种成功不代表其余两种已经通过。

### 9.5 文件名不决定它是不是 UE 结构体

新建的 `AshTypes/AshStructTypes.h` 当前声明的是普通 C++ 类 `AshStructTypes`，只有构造和析构函数。它尚未声明实际的 `USTRUCT` 数据类型。

后续若要制作可在蓝图和资产中配置的武器数据结构，应关注真正的 `USTRUCT(BlueprintType)`、`F...` 类型、`GENERATED_BODY()` 和成员 `UPROPERTY`，以及对应的 generated 头文件。仅把文件命名为 StructTypes，不会自动产生反射结构体。

<a id="debugging"></a>

## 10. 按现象排查问题

### 10.1 按装备键没有反应

按顺序核对：

1. `IMC_Ash_Input` 是否已加入当前 LocalPlayer 的输入子系统。
2. `IA_Equip` 是否有正确的设备映射。
3. `DA_Input.AbilityInputActions` 是否配置动作与输入 Tag。
4. `DA_StartUp_Player.PlayerStartAbilities` 是否配置同一 Tag 与能力类。
5. 玩家 `PossessedBy` 是否走到能力授予，ASC 的 ActorInfo 是否已初始化。
6. 能力是否已授予、是否允许激活、是否正确结束了上一次执行。

### 10.2 剑在手上，动画仍然空手

1. 确认 `CurrentEquippedWeaponTag` 已设置在当前玩家的战斗组件上。
2. 动画调试对象选择运行中的玩家实例。
3. 检查 `OwningPlayer` 是否有效，再逐段检查属性读取路径。
4. 检查 `Is Gameplay Tag Valid` 与 Bool 混合节点的实时值。
5. 条件已经为真时，再检查 `ArmedLocomotion` 是否有实际姿势输出。
6. 使用外部武器层时，核对实际链接的动画类；然后检查最终混合和骨骼过滤是否保留了它的输出。

### 10.3 武器位置不对

检查实际骨架上的插槽、父骨骼、武器模型原点、挂接 Parent、挂接规则和动画中的手部位置。先用预览模型校准，再在游戏中验证挂接。

### 10.4 播放装备 Montage，但没有换到手上

检查 AnimNotify 是否在本次播放时间范围内触发、发送的 EventTag 与 `WaitGameplayEvent` 是否一致，以及事件接收后的执行连线是否连到武器挂接和状态设置。

<a id="unfinished"></a>

## 11. 当前代码的预留部分与待核对项

这些是阅读当前源码和资源时看到的实际状态，帮助复习时区分“设计目标”和“已经实现”。本次整理没有修改这些逻辑。

| 位置 | 当前状态/后续复习重点 |
| --- | --- |
| `AshCharacterAnimInstance` | 当前为空，属于额外预留层 |
| `AWeapon_Player` / `AshStructTypes` | 当前是新建模板；玩家武器专属逻辑、实际的数据结构尚待填写 |
| `UAsh_AttributeSet` | 目前没有生命、体力等属性声明 |
| `AAsh_PlayerState` | 声明了属性集字段，但当前构造函数只创建 ASC，没有创建属性集对象 |
| `AAsh_EnemyCharacter` | 当前只初始化 ActorInfo，未像玩家一样授予启动配置；战斗组件 getter 最终返回基类的空值 |
| Controller 的 `AbilityInputReleased` | 当前为空，释放输入未继续转交 ASC |
| ASC 的 `AbilityInputTagReleased` | 当前仍调用 `TryActivateAbility`，后续需要按持续/蓄力能力的释放语义完善 |
| `Input_Jump` | 已有函数和输入资源，但当前 `SetupInputComponent` 中没有相应原生绑定 |
| `GetAsh_GameplayAbility()` | 把 ASC 转成 GameplayAbility，类型不匹配，无法取得预期能力对象 |
| `GetCurrentWeapon()` / `GetWeaponData()` | 当前头文件有声明，源码中尚未找到对应实现；实际调用前需补齐 |
| 武器 Tag 与武器字典 | 当前没有配置为复制属性；ASC 开启复制并不会自动同步它们 |
| 重复占有/重新初始化 | 当前启动能力授予路径未展示去重与清理策略，后续处理重生时需要核对 |
| `AnimLayer_Player_Sword` | 资源引用 `/Game/MyGame/Animations/BS/BS_Default_Locomotion_Sword`，但当前磁盘没有对应文件；可能尚未保存或引用待整理，应在编辑器核对 |
| 动画预览配置 | 最近编辑器日志记录过 `ABP_Player` 将自身用作 preview overlay 的警告，应检查预览设置 |

当前 `.gitignore` 还忽略了整个 `Content/` 和 `.vscode/`。即使配置了 Git LFS 的资产规则，被忽略且没有跟踪的资源也不会自动进入仓库。备份项目时要单独确认蓝图、地图、动画和本地 IDE 配置的保存方式。

<a id="vscode"></a>

## 12. VS Code 与编译数据库备忘

### 12.1 两种配置不要混在一起理解

| 配置 | 负责什么 |
| --- | --- |
| `c_cpp_properties.json` | 微软 C/C++ 插件的代码解析与头文件配置 |
| `.clangd`、`compile_commands.json` | clangd 的解析参数与编译数据库 |
| `AshSoul.code-workspace` 中的 tasks / launch | 构建任务，以及按 F5 启动和调试哪个程序 |
| 用户 `keybindings.json` | 快捷键调用哪个命令 |

运行配置里的 `Launch AshSoulEditor (Development)` 与 C++ 智能提示配置名 `Win32` 是两套选择。`Win32` 在此处是配置名称，具体解析架构还要看编译器与 `intelliSenseMode`。

### 12.2 当前选择：clangd 负责代码解析

项目 `.vscode/settings.json`：

```json
{
    "C_Cpp.intelliSenseEngine": "disabled"
}
```

这关闭微软插件的重复智能提示，微软 C/C++ 调试器仍可使用。调用它的 IntelliSense 相关命令时会出现 disabled 提示，快捷键应指向当前使用的 clangd 命令。

项目根目录 `.clangd`：

```yaml
CompileFlags:
  CompilationDatabase: .vscode
  Add:
    - /std:c++20
```

clangd 使用标准名称 `compile_commands.json`。当前将 UE 生成的项目数据库复制到这个名称：

```powershell
# 在项目根目录执行；重新生成 UE 工程文件后按需同步。
Copy-Item -LiteralPath ".vscode/compileCommands_AshSoul.json" -Destination ".vscode/compile_commands.json"
```

相关 `.rsp` 文件保存了 UE 模块头文件目录与强制包含文件，复制 JSON 后仍要保留它们。数据库、生成头文件或配置变化后，重新加载窗口并等待索引完成。

### 12.3 引擎头文件报红的范围问题

项目位于 `F:/UE5PROJECT/AshSoul`，引擎位于另一个目录 `F:/UE_5.8`。项目里的 `.clangd` 配置作用于其目录树，不能自然覆盖外部引擎目录。

此前日志已确认：项目文件可以找到数据库，而单独打开 `ObjectMacros.h` 等引擎头文件时，clangd 使用了 fallback 命令，缺少 UE include 路径和宏，继而出现 `EnumClassFlags.h file not found`、未知类型等连锁错误。

处理这类问题应检查引擎文件实际采用的编译命令，再为该范围提供合适的编译数据库与 C++ 标准；不能只通过修改引擎头文件或堆项目 `includePath` 来解决。项目源码解析通过，也不能据此宣布外部引擎头文件的解析已经配置完成。[clangd 配置范围](https://clangd.llvm.org/config.html)、[头文件编译命令推导](https://clangd.llvm.org/design/compile-commands)

### 12.4 `.h` 与 `.cpp` 切换

- clangd 命令：`clangd: Switch Between Source/Header`。
- 命令 ID：`clangd.switchheadersource`。
- 快捷键：`Alt+O`；发生冲突时，让用户快捷键显式绑定 clangd，并移除微软的 `C_Cpp.SwitchHeaderSource` 绑定。
- 默认快捷键 JSON 是只读的；用户快捷键可以通过 `Ctrl+K`、再 `Ctrl+S` 的界面编辑。
- `No inline suggestion available` 表示当前没有行内建议，本身不是代码编译错误。

<a id="review"></a>

## 13. 复习顺序与自测题

### 13.1 每次沿一个功能复习

1. 先读 `Ash_Controller.cpp` 与 `AshInputComponent.h`，说明按键如何变成一个输入 Tag。
2. 再读两个 StartUp DataAsset 类，说明能力何时授予、Tag 保存到哪里。
3. 再读 ASC 与 GameplayAbility，说明授予、激活、结束、移除的区别。
4. 再读 CombatComponent，区分武器生成、登记、挂接和装备状态。
5. 最后读动画实例与 `ABP_Player → ArmedLocomotion → 武器层`，追踪状态如何变成姿势。

读到一个暂时为空的父类时，先记下它预留的职责，继续追当前行为，等后续功能真正使用它时再回看。

### 13.2 自测

<details>
<summary>1. 为什么玩家角色查到的 ASC 实际在 PlayerState 上？</summary>

角色通过接口转发查询。PlayerState 持有能力系统，Character 作为当前 Avatar 执行动作，方便把能力生命周期与某一个 Pawn 分开管理。
</details>

<details>
<summary>2. GiveAbility 后为什么不一定马上播放装备动画？</summary>

GiveAbility 只是授予。当前 OnTrigger 类型还需要输入或其他逻辑请求激活；只有项目自定义的 OnGiven 路径会在授予回调中立即请求激活。
</details>

<details>
<summary>3. 装备输入两边的 Tag 不同，会在哪里断开？</summary>

ASC 遍历 AbilitySpec 并进行 HasTagExact 时无法命中。应对照 DA_Input 的输入 Tag 与 DA_StartUp_Player 中能力对应的 Tag。
</details>

<details>
<summary>4. 设置 CurrentEquippedWeaponTag 会自动把剑挂到手上吗？</summary>

不会。它记录战斗状态；武器挂接、能力执行和动画层链接都需要对应的代码或蓝图流程。
</details>

<details>
<summary>5. ALI、C++ 基类与 Linked Layer 分别做什么？</summary>

C++ 基类复用代码和字段；ALI 约定动画层签名；Linked Layer 让主动画图使用指定实现提供的姿势。
</details>

<details>
<summary>6. 武器层继承了公共动画类，为什么还要取得主动画实例？</summary>

主实例与武器层实例是不同对象，变量各自独立。需要主实例的数据时，要明确取得它的引用或通过合适的输入传递。
</details>

<details>
<summary>7. 1D 混合空间控制角色速度吗？</summary>

它根据输入参数计算动画混合结果。角色速度由移动系统决定，本项目将 GroundSpeed 作为动画输入。
</details>

<details>
<summary>8. bIsMoving 为假，GroundSpeed 为什么可能仍大于 0？</summary>

当前 bIsMoving 根据加速度判断。松键后角色可能仍在制动移动，因此实际速度尚未归零。
</details>

<details>
<summary>9. 软引用已经设置，IsValid 为什么还可能为假？</summary>

资产路径存在不代表对象已经加载。需要区分 IsNull、IsValid 与实际加载操作。
</details>

<details>
<summary>10. VS Code 爆红是否一定代表项目无法编译？</summary>

代码解析器也依赖编译参数、生成头文件和模块路径。先读诊断来源及实际编译命令，再用真实构建核对；也不能仅凭编辑器不报红就断定构建成功。
</details>
