# AshSoul：项目架构与运行流程

获取玩家 ASC、添加/移除状态 Tag，以及蓝图 `Yes / No` 查询节点的用法，见 [GAS 标签工具类](Docs/GameplayTagFunctionLibrary.md)。

准备把玩家从 Paladin 切换为剑动画包自带的小白人时，先看 [UE4 Mannequin 迁移清单](Docs/UE4MannequinMigration.md)。该清单记录需要替换的动画、角色、武器和能力引用，当前资产尚未按清单完成切换。

**这个项目当前在搭建第三人称动作游戏的角色与武器框架。核心主线是：接收输入 → 通过 GAS 激活能力 → 播放拔剑/收剑动画 → 在动画事件时切换武器与角色状态 → 输出空手或持剑姿势。**

当前开发重点是“装备武器时，接入武器提供的动画层、能力和输入映射”。移动、视角、能力授予与武器登记已有 C++ 实现；具体装备行为主要由蓝图组织。伤害、生命值、连击、敌人 AI 尚未在当前源码中形成完整玩法。

本文依据当前磁盘上的 `Source/`、`Config/` 和 `Content/MyGame/` 整理。**C++ 实现与蓝图资产引用分别说明；蓝图只核对了保存资产中的类、节点名称和资源引用，没有在编辑器中检查全部连线，也没有运行 PIE 验证。** 以下标为“资产关系”的图表达已有资源之间的协作意图，不能作为运行成功的证明。

**重新看时，建议先只读 [标签与清理的通俗解释](#tag-guide)，再读 [从启动到拔剑的故事](#startup-story)。想对照卸下代码时，再看 [能力记录如何保存与回收](#ability-cleanup)。后面的架构和动画章节可以按需要查阅。**

<a id="tag-guide"></a>

## 先弄清这件事：旧标签没有删，卸下时清理的是哪些东西

### 1. 原来默认填的标签，后来怎么处理了

原来你在 `DA_Input` 的输入配置里填 `Player.Ability.Equip.Sword`，授予装备能力时也给能力记录填相同的 Tag，所以两端能匹配。

现在新增了专门的输入 Tag，把输入配置和能力记录里的 **InputTag** 都改用 `Input.Equip.Sword`。原来的 `Player.Ability.Equip.Sword` 继续作为装备能力自身的标识。**这里做的是分开用途，旧能力标签的定义仍然保留。**

| 行为 | 输入配置和能力记录的 InputTag | 能力自身的标识 Tag |
| --- | --- | --- |
| 装备剑 | `Input.Equip.Sword` | `Player.Ability.Equip.Sword` |
| 收剑 | `Input.Unequip.Sword` | `Player.Ability.Unequip.Sword` |
| 剑轻攻击 | `Input.Attack.Light.Sword` | `Player.Ability.Attack.Light.Sword` |
| 剑重击 | `Input.Attack.Heavy.Sword` | `Player.Ability.Attack.Heavy.Sword` |

表中轻攻击和重击的输入 Tag、能力 Tag 都已有 C++ 声明和定义。输入变量分别为 `AshSoulInputTags::Input_LightAttack_Sword`、`AshSoulInputTags::Input_HeavyAttack_Sword`，能力变量仍是 `AshTags::Abilities::Light_Attack`、`AshTags::Abilities::Heavy_Attack`。

轻攻击已经有 `GA_Light_Attack_Master` 父能力和 `GA_Light_Attack_Sword` 剑子能力资产。配置剑的轻攻击时，`DA_Input` 的动作条目和 `BP_Sword.DefaultWeaponAbilities` 的 InputTag 都应选择 `Input.Attack.Light.Sword`，武器条目的 AbilityToGrant 选择 `GA_Light_Attack_Sword`；该子能力自身的资产标签使用 `Player.Ability.Attack.Light.Sword`。重击按同样方式使用 `Input.Attack.Heavy.Sword`，具体输入动作与能力资产仍需配置。

`FAshInputAbilityBinding.AbilityToGrant` 现在限制为 `TSubclassOf<UAsh_Player_GameplayAbility>`，只接受玩家能力及其子类。轻、重攻击的 Master 蓝图若仍继承 `UAsh_GameplayAbility`，需要在编辑器的“类设置 → 父类”中改为 `Ash_Player_GameplayAbility`，再编译 Master 与剑子类，检查 `BP_Sword.DefaultWeaponAbilities` 中的类引用。应保留“剑子类 → 对应 Master → 玩家能力基类”的继承链。两处授予代码仍可直接创建 `FGameplayAbilitySpec`，无需改变 ASC 的类型；通用 `StartAbilities`、`ReactAbilities` 继续使用 `UAsh_GameplayAbility`，可容纳生成武器、受击等通用能力。

旧输入名 `Input.Attack.Light`、`Input.Attack.Heavy` 到新剑专属输入名的重定向已加入 `Config/DefaultGameplayTags.ini`，用于兼容资产中保存的旧值。编译新代码并重新启动编辑器、加载资产后，检查并保存迁移结果。旧名也属于新标签的层级父节点，因此可能仍显示在标签树里；新配置应选择带 `.Sword` 的完整叶子标签。

`InputTags.cpp` 和 `AshTags.cpp` 像一份“标签名字表”。定义名字只让这个名字可以被使用，不会自动授予能力。编辑器里选择某个 Tag，是把名字填入配置；这些配置需要运行时的代码读取才会生效。

两处 InputTag 字段目前使用 `Categories="Input,Player.Ability"`，只是让编辑器下拉框同时显示新输入标签和旧标签，方便迁移。**这个筛选不会删除、改名或自动替换任何资产中已经填好的值。**

### 2. 为什么输入与能力标签不同，仍然能找到能力

中间有一份“角色实际获得的能力记录”，叫 AbilitySpec。它记录能力类，也记录这份能力响应的输入 Tag。

```text
输入配置 DA_Input：
    IA_Equip → Input.Equip.Sword

启动配置 DA_StartUp_Player：
    InputTag = Input.Equip.Sword，AbilityToGrant = GA_Equip
    ↓ GiveAbility
ASC 中生成能力记录：
    输入 Tag = Input.Equip.Sword，执行的能力 = GA_Equip，编号 = H1（示意）

按下装备键 → Controller 送来 Input.Equip.Sword
→ ASC 检查能力记录上的输入 Tag，命中 H1
→ 尝试激活 H1 对应的 GA_Equip
```

所以，**要相同的是 `DA_Input` 与授予配置中的 InputTag。** `GA_Equip` 自身的能力标签可以是 `Player.Ability.Equip.Sword`；当前按键匹配函数检查的是 AbilitySpec 的动态输入标签，没有拿能力自身标签做这次比较。

### 3. “默认武器能力”是清单，“已授予能力”才是角色身上的记录

`BP_Sword.PlayerWeaponData.DefaultWeaponAbilities` 可以理解成这把剑的说明书：“装备我时，应该给角色哪些能力。” 它保存能力类和对应输入 Tag。

装备时，`GrantPlayerWeaponAbilities()` 读取清单，给 ASC 创建实际能力记录，并返回这些记录的 Handle。Handle 就像本次登记的编号。随后可以用 `AssignGrantedAbilitySpecHandle()` 把编号保存到这把剑上，收剑时再取出来回收。

**卸下武器后，默认配置清单仍然保留，供下次装备再读取；回收的是这次创建的能力记录。** 例如未来剑配置了轻攻击时：

| 位置 | 装备后 | 按保存的 Handle 回收后 |
| --- | --- | --- |
| 剑的 `DefaultWeaponAbilities` | 配置着“轻攻击输入 + 轻攻击能力类” | 这份配置仍保留 |
| ASC 的能力名单 | 多了一份轻攻击记录 H2，带 `Input.Attack.Light.Sword` | 本次轻攻击记录 H2 被移除 |
| C++ 标签名字表 | 定义着输入 Tag、能力 Tag 的名字 | 标签定义仍保留 |
| `DA_Input` 输入绑定 | 输入动作仍可发送对应 Tag | 绑定可以继续保留；ASC 没有对应记录时就不会命中它 |

这解释了“卸下后为什么不能再用剑的攻击”：对应输入已经找不到本次的武器能力记录。移除武器 IMC 则是另一项输入映射操作，不能代替能力回收。

### 4. 卸下时分开恢复这几项

| 要处理的内容 | 对应操作 | 处理后的意思 |
| --- | --- | --- |
| 剑的位置 | 挂回 `weapon_back` | 剑跟着背部走 |
| 当前装备状态 | 把 `CurrentEquippedWeaponTag` 设为空 Tag | 当前没有装备武器；武器登记仍可保留 |
| 武器提供的动画层 | `UnlinkAnimClassLayers`，传入原来的武器层类 | 解除这次接入的武器动画层 |
| 武器提供的输入映射 | `RemoveMappingContext`，传入同一个武器 IMC | 撤下武器按键映射，基础输入仍可保留 |
| 这次授予的武器能力 | 按保存的 Handles 调用 `RemoveGrantedAbilities()` | 内部逐项 `ClearAbility()`，移除对应能力记录 |

上面各项需要由收剑流程分别调用。`ClearAbility()` 不会替你挂回剑、修改装备字段或移除 IMC；清空装备字段也不会自动回收能力。动画通知中的 `WeaponsEquipment.Unequip` 只是一次事件标识，不是持续挂在角色身上等待你清除的状态。

当前授予函数把输入 Tag 写在 AbilitySpec 的动态标签里。回收整份记录后，这份记录上的输入匹配信息也随之移除；标签名字和配置资产中的 Tag 值继续保留，不需要另去删除名字定义。

如果 `GA_Unequip` 自身也在要回收的列表里，需要安排它完成收尾后再移除。当前 `RemoveGrantedAbilities()` 使用的是直接 `ClearAbility()`，没有单独实现“正在收剑的这份能力结束后再移除”的分支，完整执行时序仍需验证。

### 5. 当前磁盘上的迁移进度

| 位置 | 当前保存信息 | 怎么理解 |
| --- | --- | --- |
| C++ Tag 定义 | 已有装备、收剑、轻攻击、重击的独立输入 Tag，以及对应能力 Tag | 名字已经分开定义 |
| `DA_Input` | 已保存 `Input.Equip.Sword`、`Input.Unequip.Sword` | 输入端已切换到新 Tag |
| `DA_StartUp_Player` | 可见 `Input.Equip.Sword`，同时仍有 `GA_Unequip` 与旧 `Player.Ability.Unequip.Sword` 引用 | 装备输入已有新值；启动收剑条目还需在编辑器核对 |
| `BP_Sword` | 已保存收剑配置；轻攻击已有 `GA_Light_Attack_Sword` 引用，输入仍保存旧 `Input.Attack.Light` | 收剑使用新 Tag；轻攻击通过配置重定向在重新加载时迁移到 `Input.Attack.Light.Sword` |
| `GA_Equip` / `GA_Unequip` | 已有授予、保存 Handles、读取 Handles、回收等节点引用 | 接口和节点已存在，完整连线与重复装卸的运行结果仍待验证 |

按照“收剑能力由装备剑时授予”的方案，建议让 **启动配置负责生成武器和授予装备能力，武器配置负责收剑及后续攻击能力**。启动配置里原来的收剑条目应核对并迁出，避免留下一份不属于本次武器 Handles 的能力记录。仅修改输入标签，不会自动完成这项能力来源迁移；本文更新没有改动蓝图资产。

<a id="startup-story"></a>

## 先读通俗版：从启动游戏到按键拔剑，到底是谁在做事

可以把角色理解成一个人：**Character 是身体，Controller 接收你的操作，ASC 保存“这个人会哪些本领”，GameplayAbility 执行其中一个本领，CombatComponent 记武器，动画系统负责把动作表现出来。** PlayerState 持有玩家的 ASC，DataAsset 和武器数据提供各部分需要的配置。

下面按当前默认地图和本地玩家的主线来讲。启动时的输入准备、角色接管等回调由引擎安排；为了容易理解，下面按职责分步骤说明，不代表这些回调在所有运行方式下都严格依次发生。涉及蓝图的步骤，按当前保存的节点和引用解释，完整接线与运行结果仍需在编辑器确认。

### 第一步：打开地图，确定这一局使用哪些角色和控制器

启动工程后，当前默认配置让游戏进入 `LevelDefault`，使用 `BP_Ash_GameMode`。

GameMode 可以理解成这局游戏的“开局安排”：玩家用哪种身体、哪种控制器、哪种玩家状态。保存的 GameMode 里引用了 `BP_Player`、`BP_Ash_Controller` 和 `BP_Ash_PlayerState`，引擎据此建立玩家相关对象并让控制器接管角色。

这里先分清名字：`AAsh_PlayerCharacter` 是 C++ 定义的玩家角色类；`BP_Player` 是基于它配置模型、动画和启动数据的蓝图；游戏里实际跑动的是它创建出来的角色实例。**C++ 写公共功能，蓝图补具体配置，运行时对象真正干活。**

### 第二步：给玩家准备身体、摄像机、武器管理和能力管理

创建玩家角色时，`AAsh_PlayerCharacter` 的构造函数准备移动参数、弹簧臂、跟随摄像机，并创建 `UPlayerCombatComponent`。

这个战斗组件此时可以理解成一本“武器登记册”：以后生成了什么武器、当前装备什么武器，由它记录。组件创建出来并不意味着剑已经生成。

创建玩家状态时，`AAsh_PlayerState` 的构造函数创建 `UAsh_AbilitySystemComponent`，后文简称 ASC。ASC 是“能力管理者”，保存角色已获得的能力，并处理激活请求。

因此，**战斗组件在 Character 身上，玩家 ASC 在 PlayerState 身上。** Character 的 `GetAbilitySystemComponent()` 会去 PlayerState 取同一个 ASC，调用这个函数不会新建第二个能力系统。

### 第三步：控制器接管身体，把 ASC 和当前角色对应起来

控制器接管角色时，玩家角色的 `PossessedBy()` 执行当前的服务端初始化代码：找到 PlayerState 的 ASC，调用 `InitAbilityActorInfo(GetPlayerState(), this)`。

这相当于告诉能力系统：“你的管理归属是这个 PlayerState，现在负责执行动作的身体是这个 Character。” 代码里前者叫 **Owner**，后者叫 **Avatar**。后续能力才能找到该让谁播放动作、从谁身上找战斗组件。

角色接着读取自己的 `CharacterStartUpData`。`BP_Player` 保存了对 `DA_StartUp_Player` 的引用，代码通过 `LoadSynchronous()` 把这份配置加载进来。当前 `BeginPlay()` 里的玩家代码只打印调试信息；上述能力初始化入口在 `PossessedBy()`。

### 第四步：看启动配置，先给玩家“发本领”

`DA_StartUp_Player` 可以理解成“这个角色开局应该会什么”的清单。它使用的类是 `UStartUpAbility_PlayerData`。

角色调用它的 `GiveToAbilitySystemComponent()`，让它把配置中的能力逐项交给 ASC。父类 `UStartUpAbilityData` 处理通用启动能力和受击能力列表；玩家子类额外处理带输入 Tag 的玩家能力列表。

给一个能力调用 `GiveAbility()`，相当于往 ASC 的名单里登记一项“你会这个本领了”。这份登记记录叫 **AbilitySpec**，可以保存能力类、等级、输入 Tag 等信息；**获得一个本领之后，什么时候使用它，还要看激活方式。**

本项目的 `UAsh_GameplayAbility` 定了两种方式：`OnGiven` 在获得能力时尝试立即执行，适合开局生成武器；`OnTrigger` 在授予回调中不自动执行，可以等待后面的按键请求。保存的启动资产引用了生成武器、装备、收剑相关能力。

### 第五步：开局生成一把剑，挂在背上，并登记起来

保存的资源关系是：`GA_SpawnWeapon_Player` 使用 `GA_SpawnWeapon` 的公共生成流程，并提供玩家的具体配置，例如生成 `BP_Sword`、使用 `Player.Weapon.Sword` 标签、挂到 `weapon_back` 插槽。

这几件事分别解决不同的问题：

1. **生成**：世界里真正出现一个剑 Actor。
2. **挂接**：让这把剑跟着角色背部的插槽移动。
3. **登记**：调用 `RegisterSpawnedWeapon()`，让战斗组件记住“`Player.Weapon.Sword` 对应的就是这把剑”。

所以之后装备能力可以按 Tag 查到已经生成的剑。武器 Tag 是查找用的名字，实际武器是那个 Actor 对象。登记时是否顺便把它标为当前装备，由 `bRegisterAsEquippedWeapon` 参数决定。

`GA_SpawnWeapon` 保存了 `OnGiven` 配置。按当前能力基类的处理，这类能力结束时会清除自己的能力记录；这一步清除的是 ASC 里的生成能力，已经生成的剑 Actor 可以继续留在世界里。

### 第六步：把按键、动作、回调接起来，准备接收你的操作

本地控制器的 `SetupInputComponent()` 负责准备输入。它先加入 `DA_Input` 指定的基础映射 `IMC_Ash_Input`，再让 `UAshInputComponent` 按配置绑定回调。

这段可以理解成三张对照表接力：

```text
IMC_Ash_Input：某个物理按键 → IA_Equip 这个输入动作
DA_Input：IA_Equip → Input.Equip.Sword 这个输入 Tag
ASC 的能力记录：同样的 Tag → 已授予的 GA_Equip
```

`UAshInputComponent` 做的是“接线”：能力动作开始时调用 Controller 的 `AbilityInputPressed()`，并把配置里的 Tag 一起交过去。输入组件负责根据配置建立绑定，具体拔剑行为由后面的能力处理。

移动和视角也在这里绑定，但走各自的移动、转向函数。拔剑走能力输入这条线。

### 第七步：你按下装备键，控制器把“装备请求”交给 ASC

按键命中 `IA_Equip` 后，输入系统触发已绑定的 `Started` 回调，调用 `AAsh_Controller::AbilityInputPressed()`，传入装备 Tag。

Controller 先找到自己正在控制的 Pawn，把它当作 `AAsh_BaseCharacter` 使用，再通过角色的查询函数取得 PlayerState 中的 ASC。最后调用 `ASC->AbilityInputTagPressed(InputTag)`。

到这里，Controller 已经把你的意图送到了能力系统。它交过去的是 **“我要执行这个 Tag 对应的能力”**；拔剑动画、剑挂到哪里等细节由能力继续处理。

### 第八步：ASC 翻能力名单，找到对应的装备能力并尝试执行

`UAsh_AbilitySystemComponent` 遍历自己已经获得的 AbilitySpec，用 `HasTagExact()` 检查记录上的输入 Tag 是否与刚收到的 Tag 完全一样。

匹配到装备能力后，它调用 `TryActivateAbility(Spec.Handle)`。这里的 **Handle 可以理解成这份能力记录的编号**，用它定位这一次具体授予的能力。激活条件满足时，`GA_Equip` 才开始执行。

这也解释了为什么只配按键还不够：输入那一端要能送来正确的 Tag，ASC 这一端也要已经获得带相同 Tag 的能力记录。

### 第九步：装备能力让角色做拔剑动作，同时等动画发出切换信号

从这里开始，具体动作主要在 `GA_Equip` 蓝图中组织。它继承的 `UAsh_Player_GameplayAbility` 提供获取玩家角色、控制器、战斗组件的便利函数；这些函数帮助能力找到要操作的对象。

保存的装备资产包含播放拔剑 Montage 和等待 `WeaponsEquipment.Equip` 事件的节点。Montage 是这段拔剑动作的播放安排；其中放置了 `AN_SendGameplayEvent` 动画通知。

可以把这个通知理解成动画时间轴上的一句提醒：**“现在到手碰到剑的时间点了，可以切换武器位置。”** 通知通过 `SendGameplayEventToActor` 发送事件，装备能力中的 `WaitGameplayEvent` 用对应的事件 Tag 接收它。

这样武器切换可以与动画里的时间点对齐。负责找能力的输入 Tag 是 `Input.Equip.Sword`，装备能力自身用 `Player.Ability.Equip.Sword` 标识，动画发出的事件 Tag 是 `WeaponsEquipment.Equip`。它们分别表达“玩家请求装备”“这是装备能力”和“动作走到切换时间点了”。

### 第十步：到达切换时间点，处理剑的位置、状态和武器配置

保存的 `GA_Equip` 有 `HandleEquipWeapon` 相关节点与引用，可以按下面几项理解它要协调的事情。各节点的精确执行顺序仍需查看蓝图连线：

| 操作 | 用通俗的话说 |
| --- | --- |
| 按 `Player.Weapon.Sword` 查询武器 | 从战斗组件的登记册找到开局生成的那把剑 |
| 挂到 `hand_r_Weapon` | 让剑跟着右手插槽走，画面上拿在手里 |
| 设置 `CurrentEquippedWeaponTag` | 记下“当前装备的是剑”，供其他逻辑查询 |
| 读取 `PlayerWeaponData` | 看这把剑附带什么动画层、能力和输入映射 |
| `LinkAnimClassLayers` | 给主动画图接入这把剑的持剑姿势实现 |
| `GrantPlayerWeaponAbilities()` | 把剑配置的专属能力加入 ASC，并返回本次授予的记录编号 |
| `AddMappingContext` | 加入这把剑提供的按键映射 |

**把剑移到手上、记装备状态、切换姿势、授予能力，是分别执行的操作。** `AWeapon_Player` 把这些需要的配置放在一起，装备能力读取配置再逐项处理。

当前保存的剑配置引用了收剑能力。授予函数返回 Handles；`AWeapon_Player` 已提供 `AssignGrantedAbilitySpecHandle()` 保存它们，收剑时可用 `GetGrantedAbilities()` 取出再交给 ASC 回收。保存的装备/收剑蓝图已有对应节点引用，完整执行顺序仍待验证。尤其要注意：这个 getter 返回数组副本，清空副本不会自动清空剑内保存的数组，详见 [能力记录回收说明](#ability-cleanup)。

### 第十一步：动画系统持续读取角色状态，显示持剑姿势

`UAshBaseAnimInstance` 持续计算角色速度和移动状态；`UAshPlayerAnimInstance` 还处理无移动加速度时的待机计时。它们给动画蓝图提供“现在跑多快、有没有移动加速度、是否该进入放松姿势”等参数。

角色使用的 `ABP_Player` 是主动画图，组织状态机和最终姿势组合。保存的主图还读取战斗组件里的 `CurrentEquippedWeaponTag`；武器层则通过 `ALI_Player` 约定的 `ArmedLocomotion` 接口提供持武器移动姿势。

剑配置指定 `AnimLayer_Player_Sword`，它继承公共武器层 `MasterAnimLayer_Player`，使用剑的移动混合空间。主图负责整体组合，剑层提供持剑时的具体移动动作；Montage 配合动画图的 Slot 表现拔剑动作。最终你看到的，就是角色完成拔剑并使用相应姿势。

### 这一段里，每个 C++ 类分别在干什么

这张表对应上面的玩家拔剑主线。`A`、`U` 前缀是 UE 的类型命名习惯，阅读时先记后面的职责即可。

| 类 | 通俗职责 | 在本流程中的工作 |
| --- | --- | --- |
| `AAsh_BaseCharacter` | 角色公共底座 | 声明能力系统、属性集、战斗组件的查询入口，并实现能力系统查询接口；具体对象由子类提供 |
| `AAsh_PlayerCharacter` | 玩家的身体 | 创建摄像机和玩家战斗组件，设置移动参数，接管时初始化 ASC 并读取启动数据 |
| `AAsh_Controller` | 接收操作的人 | 绑定本地输入，处理移动/视角，把能力输入 Tag 交给 ASC |
| `AAsh_PlayerState` | 玩家能力系统的持有者 | 创建并保存玩家 ASC，让 Character 可以转交查询 |
| `UAsh_AbilitySystemComponent` | 能力管理者 | 保存能力记录，按输入 Tag 请求激活，授予武器能力并返回 Handles，按 Handles 回收能力 |
| `UAshInputComponent` | 输入接线工具 | 把配置里的 InputAction 绑定到 Controller 的回调，并携带对应 Tag |
| `UInputConfigData` | 输入配置表的类型 | 定义基础 IMC、原生动作列表和能力动作列表；`DA_Input` 是它的一份配置资产 |
| `UStartUpAbilityData` | 通用开局能力清单的类型 | 提供给 ASC 授予通用启动能力和受击能力的公共流程 |
| `UStartUpAbility_PlayerData` | 玩家开局能力清单的类型 | 在父类流程后，授予玩家能力并记录对应输入 Tag；`DA_StartUp_Player` 使用它 |
| `UAsh_GameplayAbility` | 所有项目能力的公共规则 | 处理 `OnGiven` 的自动激活、结束后清除，并提供公共对象查询函数 |
| `UAsh_Player_GameplayAbility` | 玩家能力的便利工具 | 帮装备、收剑等玩家能力取得角色、控制器、战斗组件 |
| `UPawnExtensionComponentBase` | Pawn 组件的公共工具 | 提供取得所属 Pawn、Controller 的模板函数，本身没有拔剑行为 |
| `UPawnCombatComponent` | 武器登记册 | 保存 Tag 到武器对象的字典、当前装备 Tag，提供登记和查询 |
| `UPlayerCombatComponent` | 玩家专用的武器登记入口 | 复用父类字典，把查询结果转换为玩家武器类型 |
| `AWeapon` | 场景中的通用武器实体 | 创建武器模型组件和碰撞盒；当前默认关闭碰撞 |
| `AWeapon_Player` | 带玩家专属配置的武器实体 | 保存 `PlayerWeaponData`，也保存这次授予能力的 Handles，供收剑时取出回收 |
| `UAshBaseAnimInstance` | 动画状态采集器 | 读取角色与移动组件，更新水平速度和移动状态 |
| `UAshCharacterAnimInstance` | 角色动画的中间基类 | 当前无新增逻辑，预留公共扩展位置 |
| `UAshPlayerAnimInstance` | 玩家主动画的数据来源 | 在通用动画参数上增加玩家引用、待机计时和放松状态 |
| `UAshPlayerLinkedAnimLayer` | 武器动画层的公共底座 | 提供获取主玩家动画实例的函数，供武器层访问主实例数据 |

`AAsh_BaseCharacter` 实现的 `IAbilitySystemInterface` 是统一的“查询能力系统”接口，不会额外创建一个 ASC。`FAshPlayerAbilitySet` 和 `FAshPlayerWeaponData` 是存数据的结构体：前者装“输入 Tag + 能力类”，后者装“武器动画层 + 能力列表 + IMC”。GameplayTag 的命名空间负责定义标签名称，这些配置本身都需要由上述函数读取后才会产生行为。

敌人的 `AAsh_EnemyCharacter`、`UAsh_EnemyGameplayAbility` 不参与这条玩家拔剑主线。前者自己创建 ASC 和属性集，后者目前基本为空。`UAsh_AttributeSet` 是以后放生命值等属性的类型，目前也为空；玩家 PlayerState 中的属性集尚未在当前构造函数里创建。

### 蓝图和资产又各自在干什么

| 名称 | 它是什么 | 在故事里的角色 |
| --- | --- | --- |
| `BP_Ash_GameMode` | 游戏规则蓝图 | 提供本局使用的玩家、控制器、PlayerState 类配置 |
| `BP_Player`、`BP_Ash_Controller`、`BP_Ash_PlayerState` | 对应 C++ 类的蓝图子类 | 把公共代码和具体资产配置组合起来 |
| `DA_StartUp_Player` | 启动数据资产 | 告诉授予流程开局要发哪些能力 |
| `DA_Input` | 输入数据资产 | 告诉输入绑定流程使用哪些动作、Tag 和基础 IMC |
| `IMC_Ash_Input`、`IA_Equip` | 输入映射与输入动作资产 | 把物理输入识别成装备动作 |
| `GA_SpawnWeapon`、`GA_SpawnWeapon_Player` | 生成武器能力蓝图及玩家子类 | 提供生成、挂接、登记的行为与剑的具体配置 |
| `BP_Sword` | 玩家武器蓝图 | 指定剑的外观以及动画层、专属能力、输入映射配置 |
| `GA_Equip`、`GA_Unequip` | 装备/收剑能力蓝图 | 组织对应动作、事件等待及状态处理 |
| `AM_Withdrawing_Sword_Montage` | 拔剑 Montage 资产 | 播放拔剑动作，在时间轴上安排通知 |
| `AN_SendGameplayEvent` | 动画通知蓝图 | 动画走到该时间点时发送 Gameplay Event |
| `ABP_Player` | 主动画蓝图 | 组织角色的状态机、动画层、Slot 和最终姿势 |
| `ALI_Player` | 动画层接口 | 约定武器层需要提供 `ArmedLocomotion` 这层姿势 |
| `MasterAnimLayer_Player`、`AnimLayer_Player_Sword` | 公共武器动画层及剑的子类 | 复用层逻辑，为剑选择具体的持剑移动动画 |

可以先记住这一条接力顺序，再回头看下面的技术图：

```text
开局配置选好玩家对象
→ Character 把 PlayerState 的 ASC 与自己对应起来
→ 启动数据把能力交给 ASC，一次性启动能力准备剑
→ 输入系统提前绑定好按键和回调
→ 按键把装备 Tag 送到 Controller，再送到 ASC
→ ASC 找到已授予的 GA_Equip 并尝试激活
→ 装备能力播放动作、等待动画事件
→ 事件到达时处理武器位置、装备状态和武器配置
→ 主动画图与剑动画层表现角色的动作和姿势
```

## 1. 先看整体架构

工程只有一个游戏运行模块 `AshSoul`，主要依赖 `EnhancedInput`、`GameplayAbilities`、`GameplayTags` 和 `GameplayTasks`。整体采用“C++ 通用框架 + DataAsset 配置 + 蓝图行为 + 分层动画”的组织方式。

```mermaid
flowchart TB
    InputData["DA_Input<br/>动作、标签、基础映射配置"] --> Controller["AAsh_Controller<br/>绑定输入，处理移动/视角，转交能力输入"]
    Controller -->|控制| Player["AAsh_PlayerCharacter<br/>角色移动、摄像机、初始化 GAS"]
    Controller -->|输入 Tag| ASC["UAsh_AbilitySystemComponent<br/>授予能力、按 Tag 请求激活"]
    Player -->|通过 PlayerState 查询| PS["AAsh_PlayerState"]
    PS -->|持有| ASC
    Player -->|拥有| Combat["UPlayerCombatComponent<br/>武器字典与当前装备 Tag"]
    Startup["DA_StartUp_Player<br/>启动能力与输入能力配置"] -->|角色加载后授予| ASC
    ASC -->|激活| GA["GameplayAbility<br/>行为执行入口"]
    GA -.->|装备蓝图调用| Combat
    Combat -->|登记和查找| Weapon["AWeapon_Player / BP_Sword<br/>武器实体与 PlayerWeaponData"]
    Weapon --> WeaponData["武器动画层、默认能力列表、武器 IMC"]
    GA -.->|播放动作、链接动画层| Anim["ABP_Player + 武器动画层"]
    Player -->|速度与加速度| Anim
    Combat -.->|装备状态供动画读取| Anim
```

图中实线表示代码职责或数据关系，虚线表示根据蓝图资产整理的协作关系；箭头不代表类继承。

| 部分 | 负责什么 | 为什么单独存在 |
| --- | --- | --- |
| Controller + InputComponent | 把物理输入转换成移动调用或能力 Tag | 集中处理输入绑定，能力无需知道具体按键 |
| Character | 场景中的角色、移动、摄像机、初始化入口 | 负责实际行动，连接输入、能力和动画 |
| PlayerState + ASC | 保存玩家能力系统及已授予的 AbilitySpec | 玩家 ASC 的持有者与当前角色分开 |
| GameplayAbility | 表达生成武器、装备、收剑等行为 | 行为可以独立配置和激活 |
| CombatComponent | 按 Tag 登记武器、查询当前装备武器 | 把武器管理从角色和能力中抽出来 |
| Weapon + WeaponData | 武器模型、碰撞组件及武器专属配置 | 不同武器可以提供不同能力、输入和姿势 |
| DataAsset | 输入配置与启动能力配置 | 让蓝图资源选择与 C++ 通用流程分开 |
| AnimInstance + 动画蓝图 | 计算动画参数、选择姿势、播放 Montage | 角色状态与具体动作资源分开组织 |

## 2. 目录分别装什么

```text
AshSoul/
├─ AshSoul.uproject                 工程、运行模块与插件声明
├─ Config/                         默认地图、输入类、Tag、资源重命名兼容配置
├─ Source/AshSoul/
│  ├─ AshSoul.Build.cs              模块依赖
│  ├─ Public/                      对外类声明
│  └─ Private/                     对应实现
│     ├─ Character/                玩家、敌人、角色基类
│     ├─ Controller/               输入入口
│     ├─ PlayerState/              玩家 ASC 持有者
│     ├─ AshGameplayAbility/       ASC、能力基类、玩家/敌人能力接口
│     ├─ Component/                输入绑定、武器登记与查询
│     ├─ DataAssets/               输入配置、通用及玩家启动配置
│     ├─ Weapon/                   武器实体
│     ├─ AnimInstance/             速度、移动状态、待机计时、动画层访问
│     ├─ AshTypes/                 公共能力条目与武器配置结构
│     ├─ AshTags/                  C++ 原生 GameplayTag 定义
│     └─ AttributeSet/             属性集占位
├─ Content/MyGame/                 本项目主要蓝图与资源
│  ├─ Character2/                  BP_Player、BP_EnemyCharacter
│  ├─ PlayerState/                 BP_Ash_PlayerState
│  ├─ Abilities/                   生成武器、装备、收剑能力
│  ├─ DataAsset/                   DA_Input、DA_StartUp_Player
│  ├─ Input/                       InputAction 与 MappingContext
│  ├─ Weapon/                      BP_Sword、剑模型与材质
│  ├─ Animations/                  主动画图、接口、武器层、混合空间、Montage
│  ├─ AnimNotify/                  AN_SendGameplayEvent
│  └─ Level/                       LevelDefault
└─ Binaries / Intermediate / Saved 构建产物、缓存、日志等本地生成内容
```

`Content/Characters/`、`Content/mask/` 等还保存了角色或贴图资源；当前玩法关系主要集中在 `Content/MyGame/`。`.gitignore` 目前忽略整个 `Content/`，因此仅还原 Git 中的源码并不能恢复本文涉及的全部蓝图资源。

## 3. 启动：地图如何连接到角色与能力系统

`DefaultEngine.ini` 指定默认地图 `LevelDefault` 和默认 GameMode `BP_Ash_GameMode`。保存的 GameMode 资产引用 `BP_Player`、`BP_Ash_Controller`、`BP_Ash_PlayerState`；玩家资产引用 `DA_StartUp_Player` 和 `ABP_Player`，控制器资产引用 `DA_Input`。

```mermaid
flowchart TD
    Map["LevelDefault<br/>配置的默认地图"] -.-> GM["BP_Ash_GameMode<br/>默认 GameMode"]
    GM -.-> PC["BP_Ash_Controller"]
    GM -.-> PS["BP_Ash_PlayerState<br/>构造时创建 ASC"]
    GM -.-> Pawn["BP_Player / AAsh_PlayerCharacter"]
    Pawn --> Possess["服务端 PossessedBy"]
    PS --> GetASC["Character 查询 PlayerState 的 ASC"]
    Possess --> GetASC
    GetASC --> Guard{"ASC 有效且具备 Authority？"}
    Guard -->|否| Stop["本次初始化返回"]
    Guard -->|是| Init["InitAbilityActorInfo<br/>Owner = PlayerState，Avatar = Character"]
    Init --> Data{"CharacterStartUpData 已配置？"}
    Data -->|否| Warn["记录警告并返回"]
    Data -->|是| Load["LoadSynchronous 同步加载"]
    Load -->|加载成功| Give["GiveToAbilitySystemComponent"]
    Give --> Common["授予 StartAbilities 和 ReactAbilities"]
    Common --> PlayerAbilities["授予 PlayerStartAbilities<br/>写入输入 Tag、等级与来源角色"]
    Pawn --> Rep["客户端 OnRep_PlayerState"]
    Rep --> ClientInit["ASC 有效时初始化 ActorInfo<br/>此路径不授予启动能力"]
```

上图虚线表示项目配置和保存资产之间的入口关系，实线表示 C++ 中的初始化逻辑。`LoadSynchronous()` 是按需同步加载，并非异步加载。

玩家与敌人的 GAS 存放位置不同：

| 对象 | ASC 存放位置 | 初始化方式 | 当前情况 |
| --- | --- | --- | --- |
| 玩家 | `AAsh_PlayerState` | `PossessedBy` / `OnRep_PlayerState`，Owner 为 PlayerState，Avatar 为角色 | 服务端还会读取启动数据并授予能力；ASC 使用 `Mixed` 模式 |
| 敌人 | `AAsh_EnemyCharacter` 自身 | `BeginPlay`，Owner 和 Avatar 都是敌人 | 创建 ASC 和属性集，使用 `Minimal` 模式；未接入启动数据授予流程 |

**注意实际代码进度：**玩家 PlayerState 声明了 `AttributeSet`，构造函数目前只创建 ASC，没有创建属性集；`UAsh_AttributeSet` 本身也是空类。此处尚无生命值、伤害或属性初始化链。

## 4. 输入：一个按键如何变成能力

输入链需要三段配置配合：

| 映射位置 | 解决的问题 | 当前示例 |
| --- | --- | --- |
| Input Mapping Context | 物理输入对应哪个 InputAction | `IMC_Ash_Input`，武器另有 `IMC_Sword` |
| `DA_Input` | InputAction 对应哪个业务 Tag | Move、Look、Equip、Unequip |
| ASC 中已授予的 AbilitySpec | 哪份能力响应这个 Tag | 启动配置或武器配置授予的能力记录 |

```mermaid
flowchart TD
    Setup["Controller.SetupInputComponent"] --> Context["加入基础 IMC，优先级 0"]
    Context --> Bind["UAshInputComponent 根据 DA_Input 绑定动作"]
    Bind --> Native["Move / Look：Triggered"]
    Native --> Move["Input_Move：按控制器 Yaw 计算方向<br/>AddMovementInput"]
    Native --> Look["Input_Look：AddYawInput / AddPitchInput"]
    Bind --> Press["能力动作：Started"]
    Press --> Forward["AbilityInputPressed：从当前 Pawn 取得 ASC"]
    Forward --> Tag["ASC.AbilityInputTagPressed"]
    Tag --> Valid{"InputTag 有效？"}
    Valid -->|否| Stop["返回"]
    Valid -->|是| Specs["遍历 GetActivatableAbilities"]
    Specs --> Match{"动态标签 HasTagExact 匹配？"}
    Match -->|是| Activate["TryActivateAbility，传入 Spec.Handle"]
    Match -->|否| Next["继续检查下一份 Spec"]
    Activate --> Next
    Bind --> Release["能力动作：Completed"]
    Release --> Empty["Controller.AbilityInputReleased<br/>当前为空，流程到此停止"]
```

`DefaultInput.ini` 已把默认输入类设为 `EnhancedPlayerInput`，默认输入组件设为 `AshInputComponent`。

当前需要区分几个事实：

- Move 和 Look 已有绑定与处理代码；`Input_Jump()` 虽然实现了 `Jump()` 调用，但 `SetupInputComponent()` 未绑定 Jump。
- 按下能力键只是请求激活，是否执行还取决于能力自身的激活条件。
- ASC 会遍历所有匹配的 Spec，没有命中后立刻退出的逻辑；重复授予同一输入 Tag 的能力时，可能发出多次激活请求。
- Controller 的释放回调为空；ASC 的 `AbilityInputTagReleased()` 虽有实现，但内容仍是 `TryActivateAbility()`，还没有形成“松键通知或结束能力”的链路。
- 加入武器 IMC 只改变输入映射；能力授予、动作回调绑定仍由各自流程处理。

## 5. 能力：授予、激活、结束是三件事

`GiveAbility()` 给 ASC 增加一份 AbilitySpec；`TryActivateAbility()` 请求执行该份能力；`EndAbility()` 结束一次执行。项目额外用 `EAshAbilityType` 区分两种行为：

```mermaid
flowchart TD
    Give["GiveAbility：授予 AbilitySpec"] --> Callback["UAsh_GameplayAbility.OnGiveAbility"]
    Callback --> Type{"AshAbilityType"}
    Type -->|OnGiven| Auto["ActorInfo 有效且 Spec 未激活时<br/>TryActivateAbility"]
    Type -->|OnTrigger| Wait["授予回调中不自动激活<br/>等待输入或其他激活请求"]
    Wait --> Input["输入 Tag 命中 Spec"]
    Input --> Try["TryActivateAbility"]
    Auto -->|激活成功| Execute["执行能力行为"]
    Try -->|激活成功| Execute
    Execute --> End["EndAbility：结束本次执行"]
    End --> Kind{"是否为 OnGiven？"}
    Kind -->|是| Clear["ActorInfo 有效时<br/>ClearAbility：移除此 Spec"]
    Kind -->|否| Keep["此基类不移除 Spec，可供后续激活"]
```

这套实现使 `OnGiven` 适合一次性的启动工作。保存的 `GA_SpawnWeapon` 资产含有 `OnGiven` 配置；`DA_StartUp_Player` 引用它的玩家子类 `GA_SpawnWeapon_Player`，同时还引用 `GA_Equip`、`GA_Unequip`。

### 5.1 生成武器的资产关系

```mermaid
flowchart LR
    Startup["DA_StartUp_Player"] -.-> SpawnPlayer["GA_SpawnWeapon_Player<br/>剑蓝图、武器 Tag、背部插槽配置"]
    SpawnPlayer -.-> Parent["GA_SpawnWeapon<br/>生成、挂接、登记相关节点"]
    Parent -.-> Sword["生成 BP_Sword"]
    Sword -.-> Attach["挂到角色 Mesh 的 weapon_back"]
    Attach -.-> Register["RegisterSpawnedWeapon<br/>以 Player.Weapon.Sword 登记"]
    Register --> Map["CombatComponent 保存 Tag → 武器对象"]
```

此图虚线为资产关系，生成、挂接、登记的实际连线和参数需在编辑器确认。C++ 的 `RegisterSpawnedWeapon()` 只登记已有武器，并可根据参数设置装备 Tag；它不负责生成 Actor 或改变插槽。重复登记相同 Tag 会触发检查。

### 5.2 装备时授予武器能力的代码流程

`FAshPlayerAbilitySet` 保存“输入 Tag + 能力类”，由启动配置与武器配置复用。`FAshPlayerWeaponData` 嵌在 `AWeapon_Player` 内，保存以下三组数据：

| 当前 C++ 字段 | 用途 |
| --- | --- |
| `WeaponAnimLayerToLink` | 装备时要接入的动画层类 |
| `DefaultWeaponAbilities` | 该武器提供的能力列表 |
| `WeaponInputMappingContext` | 该武器提供的输入映射 |

```mermaid
flowchart TD
    Call["GrantPlayerWeaponAbilities"] --> Guard{"Owner 有 Authority<br/>且能力数组非空？"}
    Guard -->|否| Return["返回"]
    Guard -->|是| Loop["遍历 FAshPlayerAbilitySet"]
    Loop --> Valid{"输入 Tag 和能力类都有效？"}
    Valid -->|否| Next["继续下一条，遍历完毕则返回"]
    Valid -->|是| Spec["创建 AbilitySpec<br/>SourceObject = Avatar<br/>设置等级与动态输入 Tag"]
    Spec --> Give["GiveAbility"]
    Give --> Handle{"返回 Handle 有效？"}
    Handle -->|是| Append["追加到 OutGrantedAbilityHandles"]
    Handle -->|否| Next
    Append --> Next
```

函数会追加输出 Handle，不会清空调用方数组，也没有去重逻辑。Handle 用来标识具体授予的那份能力。当前 `AWeapon_Player` 已有 `GrantedAbilitiesHandles` 字段及保存/读取函数，ASC 已有 `RemoveGrantedAbilities()` 批量回收接口。

保存的 `GA_Equip` 中已出现 `GrantPlayerWeaponAbilities`、`AssignGrantedAbilitySpecHandle` 的引用；`GA_Unequip` 已出现 `GetGrantedAbilities`、`RemoveGrantedAbilities` 的引用。**保存与回收接口已接入资产引用，是否完整正确执行仍需在编辑器核对连线并运行验证。**

<a id="ability-cleanup"></a>

### 5.3 已授予的能力记录如何保存与回收

按当前 C++ 接口和保存蓝图的引用，可把这条链读成：

```mermaid
flowchart TD
    Config["剑的 DefaultWeaponAbilities<br/>默认配置清单"] --> Grant["GrantPlayerWeaponAbilities"]
    Grant --> Specs["ASC 中增加能力记录<br/>每份记录带输入 Tag"]
    Grant --> Handles["返回这次授予记录的 Handles"]
    Handles -.-> Save["装备蓝图调用<br/>武器.AssignGrantedAbilitySpecHandle"]
    Save --> Stored["武器保存 GrantedAbilitiesHandles"]
    Stored --> Get["GetGrantedAbilities<br/>返回数组副本"]
    Get -.-> Remove["收剑蓝图调用<br/>ASC.RemoveGrantedAbilities"]
    Remove --> Clear["遍历有效 Handle<br/>ClearAbility 移除对应记录"]
    Remove --> Empty["清空传入的数组"]
```

实线表示 C++ 中的数据与处理关系，虚线表示保存资产中的蓝图调用关系；图没有证明每条蓝图执行连线已正确连接。`RemoveGrantedAbilities()` 的空数组判断已修正为 `if (InGrantedAbilityHandles.IsEmpty()) return;`，有内容时才进入回收循环。回收需要在服务端执行，函数也标了 `BlueprintAuthorityOnly`。

这里有一个容易漏掉的细节：**`GetGrantedAbilities()` 按值返回副本。** `RemoveGrantedAbilities()` 最后清空的是它收到的数组；即使能力已经回收，武器成员 `GrantedAbilitiesHandles` 仍可能留着旧编号。若要一并清空武器内的保存值，可以在回收后用 `AssignGrantedAbilitySpecHandle()` 给武器赋一个空数组；当前读取到的收剑资产尚未见该保存函数引用。下一次装备赋入新 Handles 会覆盖旧保存值，但应把回收后的保存状态也处理清楚。

另外，按这些 Handles 回收只影响这批武器授予记录。若启动配置也单独授予过同一个能力，那是另一份记录，不会因为回收了武器的编号就自动消失。

## 6. 拔剑与收剑：动画事件是行为切换的时间点

装备行为需要协调四种独立状态：武器挂在哪里、CombatComponent 记录什么、角色播放什么姿势、ASC 拥有哪些能力。单独设置装备 Tag 不会自动完成其余步骤。

### 6.1 拔剑流程：按保存资产整理

下图全部使用虚线，表示根据蓝图节点与引用整理的流程。播放 Montage 与等待事件需要配合，不能把“播放完动画后再开始等事件”当作已确认的执行顺序；事件后的多个操作也不表示已确认的精确先后。

```mermaid
flowchart TD
    Input["装备输入命中能力"] -.-> Equip["GA_Equip 激活"]
    Equip -.-> Montage["播放 AM_Withdrawing_Sword_Montage"]
    Equip -.-> Wait["WaitGameplayEvent<br/>等待 WeaponsEquipment.Equip"]
    Montage -.-> Notify["AN_SendGameplayEvent<br/>在动画时间点发送 Gameplay Event"]
    Notify -.-> Wait
    Wait -.-> Handler["HandleEquipWeapon<br/>按 Player.Weapon.Sword 获取武器"]
    Handler -.-> Attach["挂接到 hand_r_Weapon"]
    Handler -.-> State["设置 CurrentEquippedWeaponTag"]
    Handler -.-> Data["读取并缓存 PlayerWeaponData"]
    Data -.-> Layer["LinkAnimClassLayers<br/>接入剑动画层"]
    Data -.-> Grant["GrantPlayerWeaponAbilities<br/>授予武器配置的能力"]
    Grant -.-> Save["AssignGrantedAbilitySpecHandle<br/>把返回的 Handles 保存到剑"]
    Data -.-> IMC["AddMappingContext<br/>加入武器输入映射"]
```

资源中的两个插槽名分别是 `weapon_back`（背部）和 `hand_r_Weapon`（右手）。`AM_Withdrawing_Sword_Montage` 引用 `AN_SendGameplayEvent` 与 `WeaponsEquipment.Equip`，通知蓝图含有 `SendGameplayEventToActor`。

`BP_Sword` 引用剑动画层 `AnimLayer_Player_Sword`、`IMC_Sword` 和 `GA_Unequip`，当前保存的能力字段已是 `DefaultWeaponAbilities`。`DefaultEngine.ini` 中仍保留旧字段名的 PropertyRedirect，用于兼容历史资产。

### 6.2 收剑流程：现有部分与待补部分

```mermaid
flowchart TD
    Input["收剑输入命中能力"] -.-> Unequip["GA_Unequip"]
    Unequip -.-> Montage["播放 AM_Sheath_Sword_1_Montage"]
    Unequip -.-> Wait["WaitGameplayEvent<br/>等待 WeaponsEquipment.Unequip"]
    Montage -.-> Notify["AN_SendGameplayEvent<br/>发送 WeaponsEquipment.Unequip"]
    Notify -.-> Wait
    Wait -.-> Operations["收剑后的恢复操作<br/>相关节点已保存，连线时序待验证"]
    Operations -.-> Back["武器挂回背部<br/>更新 CurrentEquippedWeaponTag"]
    Operations -.-> Anim["UnlinkAnimClassLayers<br/>解除武器动画层"]
    Operations -.-> IMC["RemoveMappingContext<br/>移除武器 IMC"]
    Operations -.-> Handles["GetGrantedAbilities<br/>读取这把剑保存的 Handles"]
    Handles -.-> Cleanup["RemoveGrantedAbilities<br/>按 Handles 回收能力记录"]
```

当前保存的 `GA_Unequip` 已可见挂回背部、装备 Tag、解除动画层、移除 IMC、读取 Handles 和回收能力的相关节点引用。上图按职责分支，不代表已确认的执行先后；这些步骤能否正确闭环仍需运行验证。实际组织流程时，应先取得本次武器引用与配置，再清空当前装备 Tag，避免后续再依赖“当前装备武器”查询时取不到对象。

还要核对收剑能力的来源：`DA_StartUp_Player` 与 `BP_Sword` 都仍有 `GA_Unequip` 引用，启动资产还留有旧 `Player.Ability.Unequip.Sword` 标签，而武器资产已使用新 `Input.Unequip.Sword`。建议在编辑器核对并移出原来的启动收剑条目，让收剑由武器授予；若保留两处授予，就可能留下额外的能力记录。完整说明见 [当前迁移进度](#tag-guide)。

## 7. 动画：角色状态如何变成屏幕里的姿势

主动画实例和武器动画层是两条继承分支。下图的实线只表示 C++ 或保存资产中的继承关系，虚线表示动画层接口的实现关系。

```mermaid
flowchart TD
    Base["UAshBaseAnimInstance<br/>计算速度与移动状态"] --> Character["UAshCharacterAnimInstance<br/>当前无新增逻辑"]
    Character --> Player["UAshPlayerAnimInstance<br/>玩家引用与待机计时"]
    Player --> ABP["ABP_Player<br/>主动画图"]
    Base --> Linked["UAshPlayerLinkedAnimLayer<br/>提供主动画实例查询函数"]
    Linked --> Master["MasterAnimLayer_Player<br/>公共武器层蓝图"]
    Master --> Sword["AnimLayer_Player_Sword<br/>配置持剑移动混合空间"]
    Interface["ALI_Player<br/>ArmedLocomotion 层接口"] -.->|实现| ABP
    Interface -.->|实现| Master
```

动画参数的 C++ 计算方式：

| 变量 | 当前计算方式 | 含义 |
| --- | --- | --- |
| `GroundSpeed` | `GetVelocity().Size2D()` | 实际水平速度 |
| `bIsMoving` | 水平加速度是否大于 0 | 当前是否有移动加速度，并非速度是否非零 |
| `IdleTime` | 有移动加速度时清零，否则累加 | 无移动加速度的持续时间 |
| `bShouldRelaxed` | `IdleTime >= EnterRelaxThreshold` | 达到默认 5 秒阈值后进入放松状态 |

所以松开移动键后，角色可能仍在制动，`GroundSpeed` 尚未归零，而 `bIsMoving` 已经为假。

```mermaid
flowchart LR
    Move["Character / MovementComponent"] --> Params["C++ 更新动画参数<br/>速度、移动状态、放松状态"]
    Params -.-> Main["ABP_Player<br/>状态机与姿势选择"]
    Combat["PlayerCombatComponent<br/>CurrentEquippedWeaponTag"] -.-> Main
    Equip["装备能力读取武器动画层配置"] -.-> Link["LinkAnimClassLayers"]
    Link -.-> Armed["ArmedLocomotion<br/>剑层使用 BS_Default_Locomotion_Sword"]
    Armed -.-> Main
    Main -.-> Output["混合移动姿势、Slot / Montage<br/>输出角色骨骼姿势"]
```

第二张图实线表示已读到的 C++ 参数更新，虚线表示动画资产中的数据和姿势关系，具体混合次序需查看 AnimGraph。`ABP_Player` 保存了 `CurrentEquippedWeaponTag` 的属性访问路径、空手状态机、Linked Layer、Slot 和姿势混合相关节点。

`GetAshPlayerLinkedAnimLayer()` 虽然名称像是在取武器层，实际返回的是当前 Mesh 的主动画实例 `UAshPlayerAnimInstance*`。武器层可以借此读取主实例参数；继承同一基类不会让不同动画实例自动共享变量。

## 8. 项目里几种 Tag 不要混淆

| Tag | 当前职责 |
| --- | --- |
| `Input.Move`、`Input.Look`、`Input.Jump` | 原生输入动作的查找标识；Jump 当前未接入绑定 |
| `Input.Equip.Sword` | 装备输入与已授予能力记录的输入匹配标签 |
| `Input.Unequip.Sword` | 收剑输入与武器授予的能力记录的输入匹配标签 |
| `Input.Attack.Light.Sword` | 剑专属轻攻击输入标签，对应 `Input_LightAttack_Sword` |
| `Input.Attack.Heavy.Sword` | 剑专属重击输入标签，对应 `Input_HeavyAttack_Sword` |
| `Player.Ability.Equip.Sword` | 装备能力自身的标识；新输入配置使用独立的 `Input.Equip.Sword` |
| `Player.Ability.Unequip.Sword` | 收剑能力自身的标识；旧启动数据仍留有该标签，需要核对迁移 |
| `Player.Ability.Attack.Light.Sword` | 剑轻攻击能力自身的标识，Tag 已定义 |
| `Player.Ability.Attack.Heavy.Sword` | 剑重击能力自身的标识，Tag 已定义 |
| `Player.Weapon.Sword` | 武器字典的键及当前装备武器标识 |
| `WeaponsEquipment.Equip` | 拔剑动画时间点发送的事件标签 |
| `WeaponsEquipment.Unequip` | 收剑动画时间点发送的事件标签 |
| `Window.Combo` | 仅在配置中登记，当前源码未实现连击窗口逻辑 |

输入 Tag 存在输入配置和 AbilitySpec 中；装备 Tag 是战斗组件字段；事件 Tag 表示一次通知。它们使用同一种 `FGameplayTag` 类型，但存储位置和用途不同。给 `CurrentEquippedWeaponTag` 赋值，也不会自动给 ASC 增加一个状态 Tag。

## 9. 当前到底做到哪里

| 功能 | 当前证据与进度 |
| --- | --- |
| 移动、视角、跟随摄像机 | 有完整的基础 C++ 处理路径，尚未在本次运行验证 |
| 玩家能力系统初始化 | PlayerState 创建 ASC，角色设置 ActorInfo 并加载启动数据 |
| 能力按键激活 | 已按精确输入 Tag 查找 Spec 并请求激活 |
| 一次性启动能力 | `OnGiven` 授予时请求激活，结束时清除自身 Spec |
| 武器生成与登记 | C++ 登记/查询已实现；保存蓝图含生成、背部挂接及登记相关资源 |
| 拔剑与武器动画层 | 装备能力、Montage、事件通知、挂接、动画层、IMC 等节点或引用均已保存 |
| 武器能力动态授予与保存 | C++ 已实现授予、武器 Handle 保存与读取、批量回收；装备/收剑资产已有对应节点引用 |
| 输入 Tag 与能力 Tag 分开 | 装备、收剑、轻攻击、重击 Tag 已定义；DA_Input 和剑的收剑配置已使用新输入 Tag，启动收剑旧条目仍需核对迁移 |
| 收剑闭环 | 挂回背部、装备状态、动画层、IMC、能力回收相关节点已保存；时序、武器内部 Handles 清空和多次装卸仍待验证 |
| 轻攻击与重击 | 已定义剑专属输入 Tag 与独立能力 Tag；轻攻击已有父/子能力资产，输入映射、动作流程和重击资产仍需配置或验证 |
| 跳跃与释放输入 | Jump 未绑定；释放回调未接通 |
| 属性、伤害、敌人 AI、连击 | 属性集/敌人能力类基本为空，未发现完整实现；StateTree 插件启用不代表 AI 已实现 |
| 多人同步 | ASC 开启复制；武器字典和装备 Tag 未声明复制，不能据此认定装备已完成多人同步 |

另外几处接口需要阅读时留意：`GetAsh_GameplayAbility()` 当前把 ASC 转换为能力类，与其返回类型不匹配；基类 `GetCurrentWeapon()` 和武器 `GetWeaponData()` 只有声明，当前源码未找到定义。它们不应被当作已完成的查询入口。

如果继续开发，优先在编辑器检查 **授予 → 保存到武器 → 收剑取出 → 按 Handle 回收 → 清空武器保存值 → 再次装备** 这一整条循环，同时核对启动配置里的旧收剑条目，以及回收当前正在执行的收剑能力时的结束顺序。

## 10. 对照代码的阅读入口

| 想弄清什么 | 从这里开始 |
| --- | --- |
| 游戏从哪里启动 | [DefaultEngine.ini](Config/DefaultEngine.ini) 的 `GameMapsSettings` |
| 玩家何时初始化 ASC | [Ash_PlayerCharacter.cpp](Source/AshSoul/Private/Character/Ash_PlayerCharacter.cpp) 的 `PossessedBy` / `OnRep_PlayerState` |
| 玩家 ASC 到底在哪创建 | [Ash_PlayerState.cpp](Source/AshSoul/Private/PlayerState/Ash_PlayerState.cpp) |
| 输入怎么交给能力系统 | [Ash_Controller.cpp](Source/AshSoul/Private/Controller/Ash_Controller.cpp) → [AshInputComponent.h](Source/AshSoul/Public/Component/AshInputComponent.h) → [Ash_AbilitySystemComponent.cpp](Source/AshSoul/Private/AshGameplayAbility/Ash_AbilitySystemComponent.cpp) |
| 启动能力如何授予 | [StartUpAbilityData.cpp](Source/AshSoul/Private/DataAssets/StartUpAbilityData.cpp) → [StartUpAbility_PlayerData.cpp](Source/AshSoul/Private/DataAssets/StartUpAbility_PlayerData.cpp) |
| 能力自动执行和结束时做什么 | [Ash_GameplayAbility.cpp](Source/AshSoul/Private/AshGameplayAbility/Ash_GameplayAbility.cpp) |
| 武器登记、当前装备如何查询 | [PawnCombatComponent.cpp](Source/AshSoul/Private/Component/PawnCombatComponent.cpp) |
| 武器携带哪些配置 | [AshStructTypes.h](Source/AshSoul/Public/AshTypes/AshStructTypes.h)、[Weapon_Player.h](Source/AshSoul/Public/Weapon/Weapon_Player.h) |
| 动画参数从哪来 | [AshBaseAnimInstance.cpp](Source/AshSoul/Private/AnimInstance/AshBaseAnimInstance.cpp) → [AshPlayerAnimInstance.cpp](Source/AshSoul/Private/AnimInstance/Player/AshPlayerAnimInstance.cpp) |
| 拔剑、收剑的具体执行图 | 编辑器打开 `Content/MyGame/Abilities/PlayerAbilities/EquipWeapon/GA_Equip` 与 `GA_Unequip` |
| 最终姿势如何组合 | 编辑器打开 `ABP_Player`、`MasterAnimLayer_Player`、`AnimLayer_Player_Sword` |

流程图使用 Mermaid。支持 Mermaid 的 Markdown 阅读器可直接显示；纯文本阅读时，可沿节点和箭头追踪流程。本地现有日志记录的引擎版本为 **UE 5.8.4**；`.uproject` 使用引擎关联 GUID，实际打开工程以本机关联版本为准。
