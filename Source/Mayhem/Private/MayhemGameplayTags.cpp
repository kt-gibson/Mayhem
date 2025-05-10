// Fill out your copyright notice in the Description page of Project Settings.


#include "MayhemGameplayTags.h"
#include "GameplayTagsManager.h"

FMayhemGameplayTags FMayhemGameplayTags::GameplayTags; //This explicitly declares the variable outlined in the header file

void FMayhemGameplayTags::InitializeNativeGameplayTags()
{
	//Core Attribute Tags (Health, Resource)
	GameplayTags.Attributes_Core_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.MaxHealth"),
		FString("Maximum health value"));

	GameplayTags.Attributes_Core_MaxChaos = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.MaxChaos"),
		FString("Maximum chaos value"));

	GameplayTags.Attributes_Core_Health = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.Health"),
		FString("Current health value"));

	GameplayTags.Attributes_Core_Chaos = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Core.Chaos"),
		FString("Current chaos value"));

	//Secondary Attribute Tags (Resistances, critical hits, etc)
	GameplayTags.Attributes_Secondary_CriticalHitChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitChance"),
		FString("Chance a character has to score a critical hit."));

	GameplayTags.Attributes_Secondary_CriticalHitDamage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitDamage"),
		FString("Amount of damage done on a critical hit."));

	GameplayTags.Attributes_Secondary_CriticalHitResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.CriticalHitResist"),
		FString("Value that reduces the chance of scoring a critical hit."));

	GameplayTags.Attributes_Secondary_SpellPenetration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.SpellPenetration"),
		FString("Amount of damage that ignores resistances."));

	//Meta attributes
	GameplayTags.Attributes_Meta_IncomingXP = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Meta.IncomingXP"),
		FString("Incoming XP meta attribute."));

	//Background Attributes
	GameplayTags.Attributes_Background_IgniteChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Background.IgniteChance"),
		FString("Chance to ignite the target."));

	GameplayTags.Attributes_Background_IgniteDamageBonus = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Background.IgniteDamageBonus"),
		FString("Bonus damage granted against ignited targets."));

	GameplayTags.Attributes_Background_IgniteSpreadChance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Background.IgniteSpreadChance"),
		FString("Chance that ignite spreads to nearby targets."));

	//Input Tags
	GameplayTags.InputTag_LMB = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.LMB"),
		FString("Tag for left mouse button"));

	GameplayTags.InputTag_RMB = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.RMB"),
		FString("Tag for right mouse button"));

	GameplayTags.InputTag_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.1"),
		FString("Tag for 1 key"));

	GameplayTags.InputTag_2 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.2"),
		FString("Tag for 2 key"));

	GameplayTags.InputTag_3 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.3"),
		FString("Tag for 3 key"));

	GameplayTags.InputTag_4 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.4"),
		FString("Tag for 4 key"));

	GameplayTags.InputTag_Ultimate = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.Ultimate"),
		FString("Tag for Ultimate key"));

	GameplayTags.InputTag_Dash = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.Dash"),
		FString("Tag for Dash key"));

	GameplayTags.InputTag_Passive_1 = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("InputTag.Passive.1"),
		FString("Tag for passive 1"));

	//Damage Tags
	GameplayTags.Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage"),
		FString("Damage"));

	//Damage Types
	GameplayTags.Damage_Fire = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Fire"),
		FString("Fire damage type"));

	GameplayTags.Damage_Cold = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Cold"),
		FString("Cold damage type"));

	GameplayTags.Damage_Lightning = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Lightning"),
		FString("Lightning damage type"));

	GameplayTags.Damage_Poison = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Poison"),
		FString("Poison damage type"));

	GameplayTags.Damage_Physical = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Physical"),
		FString("Physical damage type"));

	GameplayTags.Damage_Immune = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Damage.Immune"),
		FString("Immune to damage type"));
	
	//Damage Resistances
	GameplayTags.Attributes_Secondary_FireResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.FireResist"),
		FString("Reduces fire based damage.")); //Retrieve the gameplay tags manager to add any desired tags

	GameplayTags.Attributes_Secondary_ColdResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.ColdResist"),
		FString("Reduces cold based damage."));

	GameplayTags.Attributes_Secondary_LightningResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.LightningResist"),
		FString("Reduces lightning based damage."));

	GameplayTags.Attributes_Secondary_PoisonResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.PoisonResist"),
		FString("Reduces poison based damage."));

	GameplayTags.Attributes_Secondary_PhysicalResist = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Attributes.Secondary.PhysicalResist"),
		FString("Reduces Physical based damage."));

	//Debuffs
	GameplayTags.Debuff_Burn = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Burn"),
		FString("Debuff for fire/burn damage."));

	GameplayTags.Debuff_Stun = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Stun"),
		FString("Debuff for stun."));

	GameplayTags.Debuff_Chance = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Chance"),
		FString("Chance for debuff."));

	GameplayTags.Debuff_Damage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Damage"),
		FString("Damage for debuff."));

	GameplayTags.Debuff_Duration = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Duration"),
		FString("Duration for debuff."));

	GameplayTags.Debuff_Frequency = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Debuff.Frequency"),
		FString("Frequency for debuff."));

	//Map of damage types to resistances - TODO: Implement damage types and resist calculations in ExecCalc_Damage - this means mapping them properly in that class
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Fire, GameplayTags.Attributes_Secondary_FireResist);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Cold, GameplayTags.Attributes_Secondary_ColdResist);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Lightning, GameplayTags.Attributes_Secondary_LightningResist);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Poison, GameplayTags.Attributes_Secondary_PoisonResist);
	GameplayTags.DamageTypesToResistances.Add(GameplayTags.Damage_Physical, GameplayTags.Attributes_Secondary_PhysicalResist);

	//Map of debuffs to damage types
	GameplayTags.DamageTypesToDebuffs.Add(GameplayTags.Damage_Fire, GameplayTags.Debuff_Burn);
	//GameplayTags.DamageTypesToDebuffs.Add(GameplayTags.Damage_Fire, GameplayTags.Debuff_Stun);

	//Effects
	GameplayTags.Effects_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Effects.HitReact"),
		FString("Tag granted when Hit Reacting"));

	//Abilities
	GameplayTags.Abilities_Attack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Attack"),
		FString("Attack ability tag"));

	GameplayTags.Abilities_Secondary_Attack = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.SecondaryAttack"),
		FString("Secondary attack ability tag"));

	GameplayTags.Abilities_Summon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Summon"),
		FString("Summon ability tag"));

	GameplayTags.Abilities_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.None"),
		FString("No Ability - Like the nullptr for ability tags"));

	GameplayTags.Abilities_Fire_Firebolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.Firebolt"),
		FString("Firebolt ability tag"));

	GameplayTags.Abilities_Fire_Meteor = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.Meteor"),
		FString("Meteor ability tag"));

	GameplayTags.Abilities_Fire_Fireblast = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.Fireblast"),
		FString("Fireblast ability tag"));

	GameplayTags.Abilities_Fire_PlasmaBeam = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.PlasmaBeam"),
		FString("PlasmaBeam ability tag"));

	GameplayTags.Abilities_Fire_Fireball = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.Fireball"),
		FString("Fireball ability tag"));

	GameplayTags.Abilities_Fire_Implosion = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.Implosion"),
		FString("Implosion ability tag"));

	GameplayTags.Abilities_Fire_FireWall = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Fire.FireWall"),
		FString("Fire Wall ability tag"));

	//Triggered abilities
	GameplayTags.Abilities_Triggered_Detonate = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Triggered.Detonate"),
		FString("Detonate ability tag"));

	GameplayTags.Abilities_Triggered_IgniteSpread = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Triggered.IgniteSpread"),
		FString("Ignite Spread ability tag"));

	GameplayTags.Abilities_Triggered_FrostShield = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Triggered.FrostShield"),
		FString("Frost Shield ability tag"));

	// Passive spells
	GameplayTags.Abilities_Passive_FlamesOfChaos = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.FlamesOfChaos"),
		FString("Flames Of Chaos passive ability tag"));

	GameplayTags.Abilities_Passive_GlassCannon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.GlassCannon"),
		FString("Glass Cannon passive ability tag"));

	GameplayTags.Abilities_Passive_ElementalResilience = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.ElementalResilience"),
		FString("Elemental Resilience passive ability tag"));

	GameplayTags.Abilities_Passive_Overpower = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.Overpower"),
		FString("Overpower passive ability tag"));

	GameplayTags.Abilities_Passive_ArcaneAegis = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.ArcaneAegis"),
		FString("Arcane Aegis passive ability tag"));

	GameplayTags.Abilities_Passive_SoulHarvest = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.SoulHarvest"),
		FString("Soul Harvest passive ability tag"));

	GameplayTags.Abilities_Passive_WitheringBlast = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.WitheringBlast"),
		FString("Withering Blast passive ability tag"));

	GameplayTags.Abilities_Passive_ListenForEvent = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Passive.ListenForEvent"),
		FString("ListenForEvent passive ability tag"));

	GameplayTags.Abilities_HitReact = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.HitReact"),
		FString("Hit react ability"));

	GameplayTags.Abilities_Status_Eligible = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Status.Eligible"),
		FString("Eligible status"));

	GameplayTags.Abilities_Status_Equipped = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Status.Equipped"),
		FString("Equipped status"));

	GameplayTags.Abilities_Status_Locked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Status.Locked"),
		FString("Locked status"));

	GameplayTags.Abilities_Status_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Status.None"),
		FString("None status"));

	GameplayTags.Abilities_Status_Unlocked = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Status.Unlocked"),
		FString("Unlocked status"));

	GameplayTags.Abilities_Type_Offensive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.Offensive"),
		FString("Offensive ability type"));

	GameplayTags.Abilities_Type_Hand_Left = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.Hand.Left"),
		FString("Left Hand ability type"));

	GameplayTags.Abilities_Type_Hand_Right = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.Hand.Right"),
		FString("Right Hand ability type"));

	GameplayTags.Abilities_Type_Passive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.Passive"),
		FString("Passive ability type"));

	GameplayTags.Abilities_Type_CorePassive = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.CorePassive"),
		FString("Core Passive ability type"));

	GameplayTags.Abilities_Type_None = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Type.None"),
		FString("None ability type"));

	//Cooldowns
	GameplayTags.Cooldown_Fire_Firebolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.Firebolt"),
		FString("Firebolt cooldown tag"));

	GameplayTags.Cooldown_Fire_Fireblast = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.Fireblast"),
		FString("Fireblast cooldown tag"));

	GameplayTags.Cooldown_Fire_Meteor = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.Meteor"),
		FString("Meteor cooldown tag"));

	GameplayTags.Cooldown_Dash = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Dash"),
		FString("Dash cooldown tag"));

	GameplayTags.Cooldown_Fireball = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.Fireball"),
		FString("Fireball cooldown tag"));

	GameplayTags.Cooldown_Implosion = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Fire.Implosion"),
		FString("Implosion cooldown tag"));

	GameplayTags.Abilities_Channeling = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Channeling"),
		FString("Channeling ability tag"));
	//Ability granted tags

	//Combat Sockets
	GameplayTags.CombatSocket_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.Weapon"),
		FString("Weapon Socket"));

	GameplayTags.CombatSocket_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.RightHand"),
		FString("Right Hand Socket"));

	GameplayTags.CombatSocket_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("CombatSocket.LeftHand"),
		FString("Left Hand Socket"));

	//Montages
	GameplayTags.Montage_Attack_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.1"),
		FString("Attack 1"));

	GameplayTags.Montage_Attack_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.2"),
		FString("Attack 2"));

	GameplayTags.Montage_Attack_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.3"),
		FString("Attack 3"));

	GameplayTags.Montage_Attack_Weapon = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.Weapon"),
		FString("Attack Weapon"));

	GameplayTags.Montage_Attack_RightHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.RightHand"),
		FString("Attack RightHand"));

	GameplayTags.Montage_Attack_LeftHand = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Montage.Attack.LeftHand"),
		FString("Attack LeftHand"));

	//Enemies

	//Skeleton Warlord
	GameplayTags.Abilities_Warlord_Pull = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Warlord.Pull"),
		FString("Warlord pull ability"));

	GameplayTags.Cooldown_Warlord_Pull = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Warlord.Pull"),
		FString("Pull cooldown tag"));

	GameplayTags.Abilities_Warlord_AOE = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Warlord.AOE"),
		FString("Warlord AOE ability"));

	GameplayTags.Cooldown_Warlord_AOE = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Cooldown.Warlord.AOE"),
		FString("AOE cooldown tag"));

	//Skeleton Mage
	GameplayTags.Abilities_Mage_Teleport = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Mage.Teleport"),
		FString("Mage teleport ability"));

	GameplayTags.Abilities_Mage_LightningCircle = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Mage.LightningCircle"),
		FString("Mage Lightning Circle ability"));

	//Skeleton Warrior
	GameplayTags.Abilities_Warrior_Whirlwind = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Warrior.Whirlwind"),
		FString("Warrior Whirlwind ability"));
	GameplayTags.Abilities_Warrior_Enrage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Warrior.Enrage"),
		FString("Warrior Enrage ability"));

	//Golem
	GameplayTags.Abilities_Golem_FrostBolt = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Golem.FrostBolt"),
		FString("Golem frost bolt ability"));
	GameplayTags.Abilities_Golem_FrostBursts = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Golem.FrostBursts"),
		FString("Golem frost bursts ability"));
	GameplayTags.Abilities_Golem_FrostStorm = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Golem.FrostStorm"),
		FString("Golem frost storm ability"));
	GameplayTags.Abilities_Golem_FrostShield = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Golem.FrostShield"),
		FString("Golem frost shield ability"));
	GameplayTags.Abilities_Golem_FrostBoltStorm = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Abilities.Golem.FrostBoltStorm"),
		FString("Golem Frost Bolt Storm ability"));

	//Loot
	GameplayTags.Loot_Spell = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Loot.Spell"),
		FString("Tag denoting the spell loot category."));

	GameplayTags.Loot_Perk = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Loot.Perk"),
		FString("Tag denoting the perk loot category."));

	GameplayTags.Loot_Effect = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Loot.Effect"),
		FString("Tag denoting the effect loot category."));

	GameplayTags.Loot_Modifier = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Loot.Modifier"),
		FString("Tag denoting the modifier loot category."));

	GameplayTags.Modifier_XP_Gain = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Modifier.XP.Multiplier"),
		FString("Tag denoting XP multiplier."));

	GameplayTags.Modifier_Level_Cap = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("Modifier.LevelCap"),
		FString("Tag denoting Level Cap modifier."));

	//Card
	GameplayTags.TCG_Player = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.Player"),
		FString("Tag denoting player related TCG item."));

	GameplayTags.TCG_Enemy = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.Enemy"),
		FString("Tag denoting enemy related TCG item."));

	//Card Effect Tags
	GameplayTags.TCG_CardEffect_NoEffect = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.NoEffect"),
		FString("Tag denoting no card effect."));

	GameplayTags.TCG_CardEffect_Martyr = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Martyr"),
		FString("Tag denoting the martyr card effect."));

	GameplayTags.TCG_CardEffect_WellOfPower = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.WellOfPower"),
		FString("Tag denoting well of power card effect."));

	GameplayTags.TCG_CardEffect_BattleForged = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.BattleForged"),
		FString("Tag denoting battleforged card effect."));

	GameplayTags.TCG_CardEffect_Withdraw = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Withdraw"),
		FString("Tag denoting the withdraw card effect."));

	GameplayTags.TCG_CardEffect_Swipe = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Swipe"),
		FString("Tag denoting the swipe card effect."));

	GameplayTags.TCG_CardEffect_Rush = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Rush"),
		FString("Tag denoting the rush card effect."));

	GameplayTags.TCG_CardEffect_Detonate = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Detonate"),
		FString("Tag denoting the detonate card effect."));

	GameplayTags.TCG_CardEffect_MassHeal = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.MassHeal"),
		FString("Tag denoting the mass heal card effect."));

	GameplayTags.TCG_CardEffect_Aegis = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Aegis"),
		FString("Tag denoting the aegis card effect."));

	GameplayTags.TCG_CardEffect_Rejuvination = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Rejuvination"),
		FString("Tag denoting the rejuvination card effect."));

	GameplayTags.TCG_CardEffect_CommandingPresence = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.CommandingPresence"),
		FString("Tag denoting the commanding presence card effect."));

	GameplayTags.TCG_CardEffect_Sabotage = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Sabotage"),
		FString("Tag denoting the sabotage card effect."));

	GameplayTags.TCG_CardEffect_Mimic = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Mimic"),
		FString("Tag denoting the mimic card effect."));

	GameplayTags.TCG_CardEffect_Invigorate = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("TCG.CardEffect.Invigorate"),
		FString("Tag denoting the invigorate card effect."));

	//Realm Effect Tags
	GameplayTags.RealmEffect_MaxHealth = UGameplayTagsManager::Get().AddNativeGameplayTag(
		FName("RealmEffect.MaxHealth"),
		FString("Tag denoting a max health buff received by the realm."));
}
