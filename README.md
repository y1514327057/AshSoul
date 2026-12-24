# AshSoul：项目暂停记录与复习笔记

更新日期：2026-12-24。当前停在“装备武器时授予专属能力，并返回能力 Handle”这一步。

这份文档供暂停项目后阅读。先理解需求、职责和调用关系，再按需要查代码。不需要边读边修改，也不用一次读完。

依据：本次磁盘上保存的 C++、项目配置、蓝图资产的名称与引用信息，以及本轮提供的装备蓝图截图。C++ 中已实现的逻辑、截图中的蓝图逻辑、后续设计目标会分别说明。读取资产引用不能证明完整执行连线或运行结果；本次没有编译、启动 PIE 或修改游戏逻辑。

**建议第一次只读下面的“暂停位置”“为什么拆成这些类”和第 13 章。其余章节作为查阅资料。**

<a id="pause"></a>

## 暂停位置：现在做到哪里了

项目当前围绕一件事展开：**角色可以接收输入，通过 GAS 执行装备行为，让武器位置、装备状态、动画和输入配置一起变化。**

| 部分 | 本次确认的状态 | 阅读时怎么理解 |
| --- | --- | --- |
| 移动、视角输入 | C++ 已绑定 Move、Look，角色有移动和摄像机配置 | 输入先让角色行动，再把实际速度交给动画 |
| 玩家能力系统 | ASC 创建在 PlayerState；角色初始化 ActorInfo 并授予启动能力 | ASC 记录角色获得了哪些能力 |
| 武器管理 | 有登记字典、当前装备 Tag、按 Tag 查询接口 | 记录带了什么、当前拿着什么 |
| 装备/收剑资产 | `GA_Equip`、`GA_Unequip` 和两份对应 Montage 已保存 | 资产存在，运行是否完整仍需逐段验证 |
| 玩家武器配置 | 已包含动画层、默认能力数组、输入映射上下文 | 武器携带一组配置，装备流程读取它 |
| 新增授予接口 | `GrantPlayerWeaponAbilities()` 已实现，并输出 Handle 数组 | 这就是当前暂停的代码位置 |
| 能力移除与输入清理 | C++ 尚未实现对应的武器批量移除接口；未验证蓝图清理闭环 | 这是以后继续的内容，不当作已完成 |

### 先用普通话讲一遍

> 开始游戏时，角色初始化自己的能力系统，启动配置给角色一些初始能力。玩家按下装备键，输入系统把一个标签交给能力系统，能力系统找到装备能力并执行。装备能力播放拔剑动画；动画到指定时刻发事件，再把剑挂到手上并更新装备状态。武器配置决定使用什么持剑动画层、提供什么能力，以及加入什么按键映射。收剑时，需要把这些变化按规则恢复和清理。

上面描述的是当前各部分组成的功能主线。最后的收剑清理仍属于需要完成和验证的部分。

### 当前最容易混淆的六件事

| 说法 | 实际含义 |
| --- | --- |
| 生成武器 | 创建一个武器 Actor |
| 登记武器 | 把武器对象放进 CombatComponent 的字典 |
| 挂接武器 | 把 Actor 附到手或背部的 Socket |
| 设置装备 Tag | 修改一个状态字段，供查询和动画读取 |
| 授予能力 | 给 ASC 增加一份 AbilitySpec，后续可以激活 |
| 链接动画层 | 为主动画图接入武器提供的姿势实现 |

这些操作互相配合，但调用其中一个不会自动完成其余五个。

### 下次继续时的起点

先读 [GrantPlayerWeaponAbilities 的实现](Source/AshSoul/Private/AshGameplayAbility/Ash_AbilitySystemComponent.cpp)，它现在做了这几步：

```text
武器能力配置数组
→ 跳过无效配置
→ 创建 FGameplayAbilitySpec
→ 设置来源角色、等级、输入 Tag
→ GiveAbility
→ 把返回的 Handle 加到输出数组
```

后续需要在编辑器确认：谁调用它、Handle 保存在哪里、收剑时谁负责清理。本次没有验证 `GA_Equip` 已调用新函数，也没有验证 Handles 已保存到可供收剑能力访问的对象上。

**暂存提醒：**本次保存的 `DA_StartUp_Player` 仍引用 `GA_Unequip`，`BP_Sword` 也已配置收剑能力。迁移为“装备时授予”时，要核对启动配置中的旧条目，避免重复授予。不要为了复习立即修改，先记住这个交接点。

<a id="why-design"></a>

## 为什么拆成这些类：从需求推导设计

这里解释的是当前拆分带来的作用，不代表它们都是唯一方案，也不代表这些问题已经在项目中全部出现。

| 从简单需求开始 | 需求扩展后遇到的问题 | 当前的拆分方式 |
| --- | --- | --- |
| 角色收到按键就行动 | 移动、视角、能力输入需要不同处理 | Controller 接收输入，InputComponent 封装绑定，角色执行移动 |
| 直接给角色写拔剑逻辑 | 后续还会有攻击、收剑等独立行为 | 用 GameplayAbility 表达行为，由 ASC 管理授予和激活 |
| 角色保存一把剑的变量 | 角色以后可能携带多种武器 | CombatComponent 使用 Tag 到武器对象的字典 |
| 每种武器写一套装备流程 | 大量流程相同，差异主要在动画、能力和映射 | 用 `FAshPlayerWeaponData` 保存差异，流程读取配置 |
| 在 StartupData 内定义能力条目 | 武器数据也需要“输入 Tag + 能力类” | 把 `FAshPlayerAbilitySet` 提取到公共类型文件 |
| 装备时直接遍历并授予能力 | 多个调用者都需要同样的授予步骤 | 在 ASC 中封装 `GrantPlayerWeaponAbilities()` |
| 只调用 GiveAbility | 收剑时不知道本次具体授予了哪几份能力 | 保存返回的 AbilitySpec Handle |
| 所有动画都写进主 AnimBP | 换武器时主图分支会增加 | 主图负责整体组合，武器动画层提供具体移动姿势 |
| 主图直接指定某一武器层 | 多种武器需要遵守相同的层输入输出约定 | `ALI_Player` 定义约定，运行时链接具体实现 |

例如，“把授予函数放到 ASC”意味着授予操作集中在能力管理者上。也可以先写在装备能力里；集中封装后，其他装备能力能复用，权限检查和能力记录规则也有共同入口。

### 继承、组合、接口、数据的区别

```text
继承：PlayerCombatComponent 是 PawnCombatComponent 的子类，复用武器字典和查询。
组合：PlayerCharacter 拥有 PlayerCombatComponent，把武器管理交给它。
接口：ALI_Player 约定动画层签名，实现者提供具体姿势。
数据：PlayerWeaponData 指定当前武器使用哪些动画类、能力类和输入资产。
```

不要把上面的箭头都理解成继承。角色拥有武器引用，能力调用战斗组件，这些都是对象间协作。

`UPlayerCombatComponent::GetPlayerCarriedWeaponByTag()` 当前只是调用父类查找，再 `Cast<AWeapon_Player>`。它减少调用处重复转换，不会创建第二份武器，也没有再保存一份字典。`UAshCharacterAnimInstance` 目前为空，可以先记为作者预留的扩展入口。

以后看到教程创建类，可以留下三行笔记：

```text
需求：这一步要实现什么玩家能看到的行为？
直接实现：先放在现有类里能不能做？
拆分收益：新增类减少了哪种重复、集中管理了什么、方便改哪份配置？
```

## 复习目录

- [暂停位置：现在做到哪里了](#pause)
- [为什么拆成这些类](#why-design)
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
| 武器动画、能力、输入配置 | [Weapon_Player.h](Source/AshSoul/Public/Weapon/Weapon_Player.h)、[AshStructTypes.h](Source/AshSoul/Public/AshTypes/AshStructTypes.h) |
| 装备时授予能力与返回 Handle | [Ash_AbilitySystemComponent.cpp](Source/AshSoul/Private/AshGameplayAbility/Ash_AbilitySystemComponent.cpp) |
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
| Input Action | 一个输入动作及其值类型 | `IA_ASH_Move`、`IA_ASH_Look`、`IA_Equip`、`IA_UnEquip` |
| Input Mapping Context | 哪个按键/设备输入触发哪个动作 | 基础 `IMC_Ash_Input`、武器 `IMC_Sword` |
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

当前保存的 `DA_Input` 已引用 `IA_Equip`、`IA_UnEquip`，并包含装备、收剑两个能力标签；`DA_StartUp_Player` 也引用两项能力及对应标签。输入配置和已授予 AbilitySpec 中的匹配 Tag 必须一致。以后收剑改为由武器授予时，匹配目标仍是 ASC 中的 AbilitySpec，只是配置来源变了。

要分清三段映射：

```text
IMC：物理按键 → InputAction
DA_Input + 绑定代码：InputAction → InputTag
已授予的 AbilitySpec：InputTag → GameplayAbility
```

`Add Mapping Context` 不会自动绑定输入回调，也不会自动授予能力。Controller 当前把基础 IMC 以优先级 `0` 加入；截图中的装备流程以优先级 `1` 加入武器 IMC。较高优先级用于优先处理映射，同键是否完全屏蔽低优先级动作，还受输入消费等配置影响。不能仅凭优先级推断所有按键的实际结果。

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
| `Player.Ability.Unequip.Sword` | 收剑能力标识；当前资源已配置，完整执行和清理仍需验证 |
| `Player.Weapon.Sword` | 武器字典的键，以及当前装备武器的状态值 |
| `WeaponsEquipment.Equip` | 装备时序中的 Gameplay Event 标识 |
| `WeaponsEquipment.Unequip` | 收剑时序事件；当前收剑 Montage 和能力资源中都存在该标签 |
| `Window.Combo` | 配置文件中登记的 Tag；仅登记并不代表连击功能已经实现 |

C++ 中用 `UE_DECLARE_GAMEPLAY_TAG_EXTERN` 声明、`UE_DEFINE_GAMEPLAY_TAG` 定义原生 Tag。也可以通过 GameplayTags 配置登记 Tag。

当前 `AshTags::WeaponsEquipmentEvent::Sword` 对应字符串 `Player.Weapon.Sword`。C++ 命名空间只是代码组织，不决定标签字符串的层级；两段同名 namespace 会合并，也不会产生两份独立的同名空间。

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

### 5.5 StartupData 没有变成 WeaponData：复用的是能力条目

现在公共类型文件 [AshStructTypes.h](Source/AshSoul/Public/AshTypes/AshStructTypes.h) 中的 `FAshPlayerAbilitySet` 保存：

```cpp
FGameplayTag InputTag;
TSubclassOf<UAsh_GameplayAbility> AbilityToGrant;
```

启动数据中的 `PlayerStartAbilities` 和武器数据中的 `DefaultWeaponAbilitieses` 都使用它。结构体表示共同的数据格式；何时授予、何时移除由调用流程决定。

| 使用位置 | 配置用途 | 当前授予入口 |
| --- | --- | --- |
| `UStartUpAbility_PlayerData` | 角色初始化时获得的带输入能力 | `GiveToAbilitySystemComponent()` |
| `FAshPlayerWeaponData` | 这把武器提供的专属能力 | 新增的 `GrantPlayerWeaponAbilities()` |

`UStartUpAbility_PlayerData` 仍然是独立的 DataAsset 类型。把结构体移到公共文件，是为了让启动数据和武器数据都能使用它。

### 5.6 新增函数：装备时授予能力并输出 Handle

本次实际源码中的函数签名：

```cpp
void GrantPlayerWeaponAbilities(
    const TArray<FAshPlayerAbilitySet>& InWeaponAbilities,
    int32 ApplyLevel,
    TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilityHandles);
```

实现位于 [Ash_AbilitySystemComponent.cpp](Source/AshSoul/Private/AshGameplayAbility/Ash_AbilitySystemComponent.cpp)。内部先检查服务端权限及数组是否为空，再逐项建立 Spec，设置 Avatar 来源、等级和动态输入标签，调用 `GiveAbility`，将有效 Handle 加到输出数组。

```cpp
const FGameplayAbilitySpecHandle GrantedHandle = GiveAbility(AbilitySpec);
if (GrantedHandle.IsValid())
{
    OutGrantedAbilityHandles.Add(GrantedHandle);
}
```

- **能力类**：例如 `GA_Unequip`，描述一种行为。
- **AbilitySpec**：该 ASC 获得的某一份能力记录。
- **Handle**：找到该记录的标识，用于后续查询、激活和移除。
- **输出引用 `TArray<...>&`**：函数可以修改调用方传入的数组；蓝图中通常呈现为输出参数。

当前实现会追加到输出数组，不负责清空旧内容，也没有重复授予检查。重复调用可能获得同一能力类的多份 Spec。Handle 只标识记录，不会自动移除能力，也不会自动替调用方保存到长期对象。

后续闭环的设计目标：

```text
装备 → 授予当前武器能力 → 持久保存本次 Handles
收剑 → 在合适时机移除这些能力 → 清理保存的 Handles
```

可把记录保存在装备管理对象或战斗组件等收剑逻辑能访问的位置；当前 C++ CombatComponent 尚无这样的字段。移除仍在执行的收剑能力需要考虑生命周期，不能未经安排就立即清除自身。当前唯一已有的 `ClearAbility` 路径是基类对 `OnGiven` 能力的结束清理，它不是武器能力批量回收接口。

`BlueprintAuthorityOnly` 和内部权限检查用于限制授予操作。加入武器 IMC 是本地玩家输入配置，两者执行位置不同；项目还没有因此自动具备完整的多人装备同步。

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
| 右手持剑 | `hand_r_Weapon` | UE4 骨架常见 `hand_r`；当前 Mixamo 骨架可核对 `RightHand` |
| 背部收剑 | `weapon_back` | UE4 骨架常见 `spine_03`；当前 Mixamo 骨架可核对 `Spine2` |

插槽名来自装备/生成武器资源；父骨骼列是重建时的选择建议，具体以当前角色实际使用的骨架树为准。当前主动画与装备/收剑 Montage 引用 `Paladin_J_Nordstrom_Skeleton`，不能继续默认它具有旧 UE4 骨架的骨骼名称。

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

当前资源定位：`GA_SpawnWeapon_Player`、`GA_Equip`、`GA_Unequip`、`AN_SendGameplayEvent`；拔剑为 `AM_Withdrawing_Sword_Montage`，收剑为 `AM_Sheath_Sword_1_Montage`。两份 Montage 的保存资源都包含 `UpperBody`，分别包含 `WeaponsEquipment.Equip` 与 `WeaponsEquipment.Unequip`。

事件用于把换手时机对齐到动画中的某一帧。修改装备 Tag 负责记录状态，挂接负责改变武器位置，动画层链接负责选择动作实现，三者需要各自接通。

### 6.4 新增的玩家武器子类

当前 `AWeapon_Player : public AWeapon` 已包含 `FAshPlayerWeaponData PlayerWeaponData`。父类创建静态网格和碰撞盒，关闭模拟物理与默认碰撞，禁用 Tick；玩家子类增加配置。子类 cpp 目前只有 include，没有额外 Tick 或 BeginPlay 实现。

父类负责通用武器外形和组件，子类提供玩家武器所需的配置入口。`BP_Sword` 保存资源引用了 `AnimLayer_Player_Sword`、`IMC_Sword`、`GA_Unequip` 和收剑能力标签。

### 6.5 武器配置的三个字段为什么放在一起

| 当前实际字段名 | 用途 | 配置本身会不会执行行为 |
| --- | --- | --- |
| `WeaponAnimLayerToLink` | 选择要链接的武器动画层类 | 不会，要调用 `Link Anim Class Layers` |
| `DefaultWeaponAbilitieses` | 选择武器提供的能力条目数组 | 不会，要调用授予函数 |
| `WeaponInputMappingContext` | 选择武器输入映射资产 | 不会，要向本地输入子系统添加 |

`DefaultWeaponAbilitieses` 是当前代码的实际拼写。阅读时可理解成“默认武器能力列表”；这份笔记不改字段名，以免影响已有蓝图资产。

这三个配置放在一起，是为了让装备流程读一份武器数据，就能找到该武器的姿势、行为和输入映射。`FAshPlayerWeaponData` 是结构体字段，并不是另建的 DataAsset；现在它嵌在 `AWeapon_Player` 中，由武器蓝图配置。

### 6.6 截图中的 HandleEquipWeapon 做什么

用户提供的蓝图截图展示了：

```text
Cached Weapon Data → Break Ash Player Weapon Data

Sequence.Then 0
→ 从 ActorInfo 获取角色 Skeletal Mesh
→ 读取 Weapon Anim Layer To Link
→ Link Anim Class Layers

Sequence.Then 1
→ 从玩家 Controller 获取 Enhanced Input Local Player Subsystem
→ 读取 Weapon Input Mapping Context
→ Add Mapping Context，Priority = 1
```

`Break` 是读取结构体字段，不会修改配置。`Sequence` 按输出顺序调用分支，不会等待整段动画结束。`Link Anim Class Layers` 接入武器姿势实现，也不会代替播放拔剑 Montage。

截图当时 `Default Weapon Abilitieses` 引脚未连接。随后 C++ 已增加授予和返回 Handle 的函数；蓝图后续是否接上、保存记录和清理，属于本次未验证部分。

收剑的完整目标还包含：动画时机换回背部 Socket、清空装备状态、按设计恢复动画层、移除武器 IMC、回收本次授予的能力、结束当前能力。这些是各自独立的动作，不应只看到收剑 Montage 就判定所有清理已经完成。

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

当前磁盘已有 `Animations/BS/BS_Player` 和 `BS_Default_Locomotion_Sword`；两者保存资源中都能找到 `Standard_Idle`、`Sword_And_Shield_Run__1_` 和 Paladin 骨架引用。前者此前核对为普通 BlendSpace，后者为 BlendSpace1D；采样点坐标、播放率、循环效果仍应在资产编辑器中查看，不能从名称或引用推断混合一定正确。资源名前缀 `BS_` 只是一种命名习惯。

### 8.4 Socket、Slot、Notify 的区别

| 名称 | 作用 | 装备剑的例子 |
| --- | --- | --- |
| Socket（插槽） | 定义骨骼附近的挂接位置与朝向 | `hand_r_Weapon`、`weapon_back` |
| Slot（动画槽） | 在动画图中为 Montage 姿势提供接入位置 | Montage 要经过对应 Slot 并接到有效的输出流程 |
| AnimNotify（动画通知） | 在动画时间轴的指定时刻触发行为 | 拔剑时发送装备事件 |

换骨架时除了插槽，还要检查动画兼容性、重定向以及 `Layered Blend per Bone` 的骨骼过滤设置。

当前 `ABP_Player` 保存资源已出现 Mixamo 骨骼名 `Spine`，以及 `UpperBody`。此前旧 UE4 骨骼过滤名 `spine_01` 不适用于这套骨架；本次只核对了资源信息，没有重放蒙太奇验证混合效果。

### 8.5 跑步一抽一抽与换骨架的复习记录

- 混合空间的 `GroundSpeed` 轴是速度参数，轴上的 `400`、`800` 不表示动画时长或帧数。
- 动画时长短本身不等于循环会抽动，要看循环首尾姿势、根骨/髋部位移、播放率及混合权重。
- 此前视频里出现过身体周期性前移再回弹，曾推测与跑步片段自带位移有关；这属于历史诊断推测，本次未验证是否已修复。
- 对当前由 `AddMovementInput` 驱动位移的流程，可以优先理解原地跑步动画与角色移动如何配合；Root Motion 是另一套需要明确配置的位移处理方式。
- 两个 Mixamo 角色的 Skeleton 资产本次均已在磁盘找到。不同骨架之间使用动画，要检查兼容性或正确重定向，单纯更换引用不能保证动作一致。
- 插槽偏移、骨骼过滤和预览网格都可能随模型变化，需要跟随实际使用的网格与骨架核对。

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

当前 `AshTypes/AshStructTypes.h` 已声明两个真实的 UE 结构体：`FAshPlayerAbilitySet` 和 `FAshPlayerWeaponData`，都使用 `USTRUCT(BlueprintType)`、`GENERATED_BODY()` 和成员 `UPROPERTY`，并包含 `AshStructTypes.generated.h`。

它们能够在蓝图中配置和拆分，来自这些声明及 UHT 生成代码。文件名 `StructTypes` 只是组织方式。结构体存数据，函数什么时候读取数据并执行操作，则由调用流程决定。

### 9.6 const 引用、输出引用与蓝图参数

```cpp
void Example(
    const TArray<FAshPlayerAbilitySet>& InWeaponAbilities, // 只读传入
    TArray<FGameplayAbilitySpecHandle>& OutHandles);       // 可修改调用方数组
```

上面用于说明参数类型含义。蓝图输入输出呈现还受反射规则和 metadata 影响。例如非 const 引用通常成为输出，`UPARAM(ref)` 可以显式改变相应引脚语义；`AutoCreateRefTerm` 常用于允许某些 const 引用输入不接线时构造默认值。

当前 `GetPlayerCarriedWeaponByTag` 使用按值传入的 `FGameplayTag`，用于查询的小型值类型也便于在蓝图节点上选择默认标签。编辑器节点引脚异常时，还应检查函数实际声明、完整编译结果并刷新节点。

<a id="debugging"></a>

## 10. 按现象排查问题

### 10.1 按装备键没有反应

按顺序核对：

1. `IMC_Ash_Input` 是否已加入当前 LocalPlayer 的输入子系统。
2. `IA_Equip` 是否有正确的设备映射。
3. `DA_Input.AbilityInputActions` 是否配置动作与输入 Tag。
4. 启动数据或武器能力配置是否将同一输入 Tag 记录到实际授予的 AbilitySpec。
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

### 10.5 Montage 没显示动作

分别检查能力是否激活、Montage 引用是否有效、动画与当前骨架是否兼容、Montage 的 Slot 是否接到主图有效输出，以及骨骼过滤是否包含实际骨架中的目标骨骼。当前装备与收剑 Montage 使用 `UpperBody`，因此要核对主图对应 Slot 与混合链路。

`Play Montage` 启动后立刻 `EndAbility`，可能使依赖该能力生命周期的任务结束或蒙太奇停止。应结合任务的完成、取消、中断分支安排结束时机。历史日志中的一次失败也不能直接当作当前运行结果。

### 10.6 加了武器 IMC，还是不能收剑

沿三段映射检查：武器 IMC 是否映射到正确 IA；该 IA 是否在当前 InputComponent 绑定回调；对应 InputTag 是否匹配已授予的收剑 AbilitySpec。随后才检查能力阻挡标签、激活条件和执行连线。

配置中引用了 `GA_Unequip`，不代表已经给 ASC 授予它；添加 IMC 也不代表已执行输入绑定。输入回调绑定发生在当前 Controller 的 `SetupInputComponent`，修改配置后需确认运行实例已经重新建立绑定。

### 10.7 Block 与 Cancel 怎么理解

保存的装备、收剑能力资源中包含 `Player.Ability.Equip`、`Player.Ability.Unequip` 等标签，具体列表放在哪个属性及实际效果仍应在编辑器查看。

- `Block Abilities with Tag`：能力运行期间，阻止匹配能力激活。
- `Cancel Abilities with Tag`：激活时取消匹配的正在运行能力。
- 能力自身的标签、输入匹配标签、ASC 状态标签和 Gameplay Event 标签是不同用途。
- 收剑是一个具体动作，不等于取消一个能力。结束路径未正确处理时，阻挡关系也可能影响下一次输入。

<a id="unfinished"></a>

## 11. 当前代码的预留部分与待核对项

这些是本次阅读当前源码和保存资源时看到的状态。本次只整理文档，没有修改这些逻辑；下面也不是要求暂停期间立即完成的任务清单。

| 位置 | 当前状态/后续复习重点 |
| --- | --- |
| `AshCharacterAnimInstance` | 当前为空，属于额外预留层 |
| `AWeapon_Player` / `AshStructTypes` | 已有武器数据字段和两个 USTRUCT；动画层、能力数组、IMC 三项配置均已声明 |
| `GrantPlayerWeaponAbilities` | 已实现权限检查、授予和 Handle 输出；未验证装备蓝图已接入；C++ 暂无武器 Handle 保存字段和批量回收接口 |
| 能力配置迁移 | 保存的启动资产和剑资产都引用收剑能力；改为装备时授予后需核对是否重复 |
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
| 武器输入配置 | `IMC_Sword` 已保存且被剑资产引用；具体键位、消费规则、运行时添加和移除仍需在编辑器核对 |
| 剑层与混合空间 | 引用的 `BS_Default_Locomotion_Sword` 本次已保存；采样配置和循环效果未运行验证 |
| 动画预览配置 | 以前日志记录过 `ABP_Player` 自身用作 preview overlay 的警告；这是历史记录，不当作本次新故障 |

当前 `.gitignore` 还忽略了整个 `Content/` 和 `.vscode/`。即使配置了 Git LFS 的资产规则，被忽略且没有跟踪的资源也不会自动进入仓库。备份项目时要单独确认蓝图、地图、动画和本地 IDE 配置的保存方式。

### 11.1 本次保存资产定位表

路径均位于 `Content/MyGame/` 下。这里只记录保存文件和引用，不推断完整蓝图执行结果。

| 文件或目录 | 本次确认的信息 |
| --- | --- |
| `DataAsset/DA_Input` | 引用基础 IMC、Move/Look、Equip/UnEquip 及两个能力输入标签 |
| `DataAsset/DA_StartUp_Player` | 引用生成武器、装备、收剑能力 |
| `Input/IMC_Ash_Input` | 引用基础移动/视角/跳跃及装备、收剑 IA；跳跃的 C++ 回调尚未绑定 |
| `Input/IMC_Sword` | 已存在，被剑的武器数据引用 |
| `Weapon/BP_Sword` | 引用剑动画层、武器 IMC、收剑能力及收剑标签 |
| `Abilities/common/GA_SpawnWeapon_Player` | 引用剑蓝图、`Player.Weapon.Sword`、`weapon_back` |
| `Abilities/PlayerAbilities/GA_Equip` | 引用拔剑 Montage、装备事件、手部 Socket 和动画层链接操作 |
| `Abilities/PlayerAbilities/GA_Unequip` | 引用收剑 Montage 与收剑事件 |
| `Animations/ABP_Player` | 引用 ALI、基础混合空间、Paladin 骨架，并包含 `Spine`、`UpperBody` |
| `Animations/MasterAnimLayer_Player` | 引用 ALI 和 Paladin 骨架 |
| `Animations/AnimLayer/AnimLayer_Player_Sword` | 引用 Master 层和持剑混合空间 |
| `Animations/Player/AM_Withdrawing_Sword_Montage` | 拔剑动画、`UpperBody`、装备通知事件 |
| `Animations/Player/AM_Sheath_Sword_1_Montage` | 收剑动画、`UpperBody`、收剑通知事件 |
| `Animations/char/Paladin_J_Nordstrom_Skeleton` | 当前主动画和两份装备 Montage 使用的骨架 |
| `Animations/char/Ch44_nonPBR_Skeleton` | 另一套导入角色骨架，文件已存在 |

### 11.2 暂停前后如何保留现场

本次没有操作编辑器的“保存全部”，未保存的蓝图调整不包含在磁盘快照中。以后准备关闭编辑器时，保存需要保留的资产。恢复项目时先打开原地图和原角色，确认基线，再继续修改。

本次开始整理时，已有 7 个 C++ 文件处于用户修改状态，涉及 ASC、Tag、公共结构体和启动数据；文档整理保留了这些改动，没有提交 Git，也没有调整忽略规则。由于 `Content/` 被忽略，仅保留代码提交不足以恢复所有蓝图和动画现场。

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

### 13.1 暂停期间的阅读顺序

这次可以只阅读，先放下跟教程写新功能的进度。每次读到能讲清一个小问题就可以停。

| 阅读轮次 | 只关注的问题 | 对应位置 |
| --- | --- | --- |
| 第一轮：行为 | 拔剑这件事，从按键到画面发生了什么？ | 文档开头的暂停记录、下面的复述参考 |
| 第二轮：设计 | 为什么要拆输入配置、战斗组件、武器数据、动画层？ | “为什么拆成这些类”，以及第 5、6、7 章 |
| 第三轮：代码 | 一条输入如何匹配一份已授予能力？ | Controller → AshInputComponent → ASC → 启动/武器能力配置 |
| 第四轮：当前进度 | 为什么授予后还要返回 Handle？清理由谁做？ | 第 5.6 节及第 11 章 |

阅读源码时，一次可以只打开两个相邻文件。例如先对照 `Ash_Controller.cpp` 与 `AshInputComponent.h` 看输入交接；接着看 ASC 的匹配与激活。读到调用点可以先记一句“此处交给谁”，再进入下一个文件。

读到一个暂时为空的父类时，先记下它预留的职责，继续追当前行为，等后续功能真正使用它时再回看。

### 13.2 可以照着读的复述参考

> 我的角色通过 Controller 接收输入。基础移动输入调用角色移动函数；能力输入则把 Tag 交给 ASC。ASC 持有已授予的能力记录，找到输入 Tag 匹配的记录后请求激活。装备能力负责播放拔剑动作，并在动画事件到达时切换武器挂接位置和装备状态。战斗组件保存武器字典与当前装备标签。主动画图读取状态并组合姿势，武器动画层提供持剑移动姿势。现在武器数据又加入了能力列表和输入映射，装备时可以授予武器能力并返回 Handle。接下来还需要确认蓝图接入、记录保存和收剑清理。

可以逐渐用自己的话替换其中一句，不需要第一次就背完整段。

### 13.3 对照问答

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

ASC 遍历 AbilitySpec 并进行 HasTagExact 时无法命中。应对照 DA_Input 的输入 Tag 与启动数据或武器数据中实际授予能力所用的 Tag。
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

<details>
<summary>11. 为什么把 AbilitySet 从启动数据头文件提取出来？</summary>

启动配置和武器配置都需要“输入 Tag + 能力类”的格式。提取公共结构体让两处复用格式，启动数据资产本身没有被移进武器数据。
</details>

<details>
<summary>12. 能力类和 Handle 的区别是什么？</summary>

类描述哪一种能力，Handle 标识某个 ASC 中具体授予的那份记录。记录本次授予的 Handles，后续才能精确回收；拥有 Handle 不会自动触发清理。
</details>

<details>
<summary>13. 为什么“武器配置里选了收剑能力”还不够？</summary>

配置只是数据。还需要执行授予，把输入动作绑定到回调，让回调交出的输入 Tag 命中已授予的 Spec，并且能力满足激活条件。
</details>

<details>
<summary>14. 当前暂停时，哪些内容还没有验证？</summary>

新授予函数是否已接到装备蓝图、Handle 是否持久保存、启动收剑能力是否已迁移去重，以及完整收剑清理和再次装备的结果。本次是文档整理，没有运行 PIE 或构建来确认它们。
</details>
