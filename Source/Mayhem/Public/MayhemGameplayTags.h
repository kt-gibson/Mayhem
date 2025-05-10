// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

/**
 *	MayhemGameplayTags
 * 
 *	This class serves as a singleton to store native gameplay tags
 */

struct FMayhemGameplayTags
{
public:
	static const FMayhemGameplayTags& Get() { return GameplayTags; } //Static function returns static variable, enforcing singleton pattern since only one static item can exist
	static void InitializeNativeGameplayTags();

	//Core Attributes
	FGameplayTag Attributes_Core_Health;
	FGameplayTag Attributes_Core_MaxHealth;
	FGameplayTag Attributes_Core_Chaos;
	FGameplayTag Attributes_Core_MaxChaos;

	//Secondary Attributes

	FGameplayTag Attributes_Secondary_FireResist;
	FGameplayTag Attributes_Secondary_ColdResist;
	FGameplayTag Attributes_Secondary_LightningResist;
	FGameplayTag Attributes_Secondary_PoisonResist;
	FGameplayTag Attributes_Secondary_PhysicalResist;

	FGameplayTag Attributes_Secondary_CriticalHitChance;
	FGameplayTag Attributes_Secondary_CriticalHitDamage;
	FGameplayTag Attributes_Secondary_CriticalHitResist;
	FGameplayTag Attributes_Secondary_SpellPenetration;

	FGameplayTag Attributes_Meta_IncomingXP;

	//Background Attributes
	FGameplayTag Attributes_Background_IgniteChance;
	FGameplayTag Attributes_Background_IgniteDamageBonus;
	FGameplayTag Attributes_Background_IgniteSpreadChance;
	
	//Input Attributes
	FGameplayTag InputTag_LMB;
	FGameplayTag InputTag_RMB;
	FGameplayTag InputTag_1;
	FGameplayTag InputTag_2;
	FGameplayTag InputTag_3;
	FGameplayTag InputTag_4;
	FGameplayTag InputTag_Ultimate;
	FGameplayTag InputTag_Dash;
	FGameplayTag InputTag_Passive_1;

	//DamageTypes
	FGameplayTag Damage;
	FGameplayTag Damage_Fire;
	FGameplayTag Damage_Cold;
	FGameplayTag Damage_Lightning;
	FGameplayTag Damage_Poison;
	FGameplayTag Damage_Physical;
	FGameplayTag Damage_Immune;

	//Debuffs - TODO: Add Physical damage type - will need to do gameplay tag, slot in attribute menu, and any other relevant things in BP
	FGameplayTag Debuff_Burn;
	FGameplayTag Debuff_Stun;
	FGameplayTag Debuff_Chance;
	FGameplayTag Debuff_Damage;
	FGameplayTag Debuff_Duration;
	FGameplayTag Debuff_Frequency;

	//Abilities
	FGameplayTag Abilities_None;

	FGameplayTag Abilities_Attack;
	FGameplayTag Abilities_Secondary_Attack;
	FGameplayTag Abilities_Summon;

	FGameplayTag Abilities_HitReact;

	FGameplayTag Abilities_Status_Locked;
	FGameplayTag Abilities_Status_Eligible;
	FGameplayTag Abilities_Status_None;
	FGameplayTag Abilities_Status_Unlocked;
	FGameplayTag Abilities_Status_Equipped; //For new spell menu should need: NONE, UNLOCKED, EQUIPPED

	FGameplayTag Abilities_Type_Offensive;
	FGameplayTag Abilities_Type_Hand_Left;
	FGameplayTag Abilities_Type_Hand_Right;
	FGameplayTag Abilities_Type_Passive;
	FGameplayTag Abilities_Type_CorePassive;
	FGameplayTag Abilities_Type_None;

	FGameplayTag Abilities_Passive_FlamesOfChaos; //Core fire mage perk
	FGameplayTag Abilities_Passive_GlassCannon; //Increase spell pen and reduce life
	FGameplayTag Abilities_Passive_ElementalResilience; //General increase to elemental resistance
	FGameplayTag Abilities_Passive_Overpower; //Chance to detonate enemies if you do more than their remaining HP
	FGameplayTag Abilities_Passive_ArcaneAegis; //Absorb incoming damage with chaos
	FGameplayTag Abilities_Passive_SoulHarvest; //Gain x% of enemies max health back when they are destroyed
	FGameplayTag Abilities_Passive_WitheringBlast; //Incrementally remove the damage drop off penalty from AoE attacks
	FGameplayTag Abilities_Passive_ListenForEvent;

	FGameplayTag Abilities_Fire_Firebolt;
	FGameplayTag Abilities_Fire_Meteor;
	FGameplayTag Abilities_Fire_Fireblast;
	FGameplayTag Abilities_Fire_PlasmaBeam;
	FGameplayTag Abilities_Fire_Fireball;
	FGameplayTag Abilities_Fire_Implosion;
	FGameplayTag Abilities_Fire_FireWall;

	//Triggered abilities
	FGameplayTag Abilities_Triggered_Detonate;
	FGameplayTag Abilities_Triggered_IgniteSpread;
	FGameplayTag Abilities_Triggered_FrostShield;

	//Cooldowns
	FGameplayTag Cooldown_Fire_Firebolt; //Note: Remove this when I make other abilities as firebolt should have minimal cooldown and no cost. It's a resource generator
	FGameplayTag Cooldown_Fire_Fireblast;
	FGameplayTag Cooldown_Fire_Meteor;
	FGameplayTag Cooldown_Dash;
	FGameplayTag Cooldown_Fireball;
	FGameplayTag Cooldown_Implosion;

	//Ability granted tags
	FGameplayTag Abilities_Channeling; // This tag denotes whether an ability might be channelling (eg. meteor). Used to help check stuck abilities

	//Sockets
	FGameplayTag CombatSocket_Weapon;
	FGameplayTag CombatSocket_RightHand;
	FGameplayTag CombatSocket_LeftHand;

	//Montages
	FGameplayTag Montage_Attack_1;
	FGameplayTag Montage_Attack_2;
	FGameplayTag Montage_Attack_3;

	FGameplayTag Montage_Attack_Weapon;
	FGameplayTag Montage_Attack_RightHand;
	FGameplayTag Montage_Attack_LeftHand;

	TMap<FGameplayTag, FGameplayTag> DamageTypesToResistances;
	TMap<FGameplayTag, FGameplayTag> DamageTypesToDebuffs;

	FGameplayTag Effects_HitReact;

	//TODO: Might need to include my event based tags in the CPP as well if I need to do more advanced animation logic

	//Enemy Tags - Possible future refactor - make the tag structure generic enough to be reused. For MVP just do it explicitly per enemy type
	
	//Skeleton Warlord
	FGameplayTag Abilities_Warlord_Pull;
	FGameplayTag Cooldown_Warlord_Pull;
	FGameplayTag Abilities_Warlord_AOE;
	FGameplayTag Cooldown_Warlord_AOE;

	//Skeleton Mage
	FGameplayTag Abilities_Mage_Teleport;
	FGameplayTag Abilities_Mage_LightningCircle;

	//Skeleton Warrior
	FGameplayTag Abilities_Warrior_Whirlwind;
	FGameplayTag Abilities_Warrior_Enrage;

	//Bone Pile

	//Golem
	FGameplayTag Abilities_Golem_FrostStorm;
	FGameplayTag Abilities_Golem_FrostBursts;
	FGameplayTag Abilities_Golem_FrostBolt;
	FGameplayTag Abilities_Golem_FrostShield;
	FGameplayTag Abilities_Golem_FrostBoltStorm;

	//Loot Tags
	FGameplayTag Loot_Spell;
	FGameplayTag Loot_Perk;
	FGameplayTag Loot_Effect;
	FGameplayTag Loot_Modifier;

	FGameplayTag Modifier_XP_Gain;
	FGameplayTag Modifier_Level_Cap;

	//Card Tags
	FGameplayTag TCG_Player;
	FGameplayTag TCG_Enemy;

	//Card Effect Tags
	FGameplayTag TCG_CardEffect_NoEffect;
	FGameplayTag TCG_CardEffect_Martyr; //Attack actions always target this first
	FGameplayTag TCG_CardEffect_WellOfPower; //While in play gain +1 Action Points per turn
	FGameplayTag TCG_CardEffect_BattleForged; //Gain +x shield and +x damage per damage received
	FGameplayTag TCG_CardEffect_Withdraw; //Target card (allied or enemy) is returned to hand and can be replayed
	FGameplayTag TCG_CardEffect_Swipe; //This card does x damage to those adjacent to target
	FGameplayTag TCG_CardEffect_Rush; //This card can attack immediately when played
	FGameplayTag TCG_CardEffect_Detonate; //On destruction this card does x damage to ALL cards
	FGameplayTag TCG_CardEffect_MassHeal; //Heal x cards for x HP when played
	FGameplayTag TCG_CardEffect_Aegis; //Gain x shield each turn
	FGameplayTag TCG_CardEffect_Rejuvination; //Adjacent cards are healed x HP per turn
	FGameplayTag TCG_CardEffect_CommandingPresence; //Give a card an additional attack action
	FGameplayTag TCG_CardEffect_Sabotage; //Reduce a card to 1 HP and 1 Damage
	FGameplayTag TCG_CardEffect_Mimic; //Copy the effect of another card
	FGameplayTag TCG_CardEffect_Invigorate; //Gain x AP when played
	FGameplayTag TCG_CardEffect_Armorer; //Give another card x shield
	FGameplayTag TCG_CardEffect_Weaponsmith; //Give another card x damage

	//Realm Gameplay Effect Tags - These encompass literal stat boosts to level effects (eg. lightning storm chasing player)
	FGameplayTag RealmEffect_MaxHealth;
	FGameplayTag RealmEffect_HealthRegen;
	FGameplayTag RealmEffect_IncreaseResistances;
	FGameplayTag RealmEffect_IncreaseMoveSpeed;
	FGameplayTag RealmEffect_ReduceCooldowns;


protected:


private:
	static FMayhemGameplayTags GameplayTags;

};
