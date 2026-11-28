# Client Effects List
A list of client-side effects sorted by ID in ascending order.

# Copyright
> This file is part of Hercules.
> http://herc.ws - http://github.com/HerculesWS/Hercules
> 
> Copyright (C) 2012-2022 Hercules Dev Team
> Copyright (C) Athena Dev Teams
> 
> Hercules is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
> 
> This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. 
> See the GNU General Public License for more details.
>
> You should have received a copy of the GNU General Public License along with this program.  
> If not, see <http://www.gnu.org/licenses/>.

## Description
The following is a compiled list of visual and sound effects which the client
can produce. Each list entry contains a number and a short description of the
effect. You can produce these effects ingame by using the `@effect` atcommand.
It's also possible to attach effects to item/npc scripts by using the
`specialeffect()` or `specialeffectnum()` script commands.

  ID | Constant Name                  | Description
 --: | :----------------------------- | :----------------------------------
  -1 | EF_NONE                        | None
   0 | EF_HIT1                        | Regular Hit
   1 | EF_HIT2                        | Bash
   2 | EF_HIT3                        | Melee Skill Hit
   3 | EF_HIT4                        | Melee Skill Hit
   4 | EF_HIT5                        | Melee Skill Hit
   5 | EF_HIT6                        | Melee Skill Hit
   6 | EF_ENTRY                       | Being Warped
   7 | EF_EXIT                        | Item Heal effect
   8 | EF_WARP                        | Yellow Ripple Effect
   9 | EF_ENHANCE                     | Different Type of Heal
  10 | EF_COIN                        | Mammonite
  11 | EF_ENDURE                      | Endure
  12 | EF_BEGINSPELL                  | Yellow cast aura
  13 | EF_GLASSWALL                   | Blue Box
  14 | EF_HEALSP                      | Blue restoring effect
  15 | EF_SOULSTRIKE                  | Soul Strike
  16 | EF_BASH                        | Hide
  17 | EF_MAGNUMBREAK                 | Magnum Break
  18 | EF_STEAL                       | Steal
  19 | EF_HIDING                      | (Invalid)
  20 | EF_PATTACK                     | Envenom/Poison
  21 | EF_DETOXICATION                | Detoxify
  22 | EF_SIGHT                       | Sight
  23 | EF_STONECURSE                  | Stone Curse
  24 | EF_FIREBALL                    | Fire Ball
  25 | EF_FIREWALL                    | Fire Wall
  26 | EF_ICEARROW                    | A sound (a swipe?)
  27 | EF_FROSTDIVER                  | Frost Diver (Traveling to Target)
  28 | EF_FROSTDIVER2                 | Frost Diver (Hitting)
  29 | EF_LIGHTBOLT                   | Lightning Bolt
  30 | EF_THUNDERSTORM                | Thunder Storm
  31 | EF_FIREARROW                   | Weird bubbles launching from feet
  32 | EF_NAPALMBEAT                  | Small clustered explosions
  33 | EF_RUWACH                      | Ruwach
  34 | EF_TELEPORTATION               | Old Map Exit Animation (unused)
  35 | EF_READYPORTAL                 | Old Warp Portal (unused)
  36 | EF_PORTAL                      | Old Warp Portal (unused)
  37 | EF_INCAGILITY                  | AGI Up
  38 | EF_DECAGILITY                  | AGI Down
  39 | EF_AQUA                        | Aqua Benedicta
  40 | EF_SIGNUM                      | Signum Crucis
  41 | EF_ANGELUS                     | Angelus
  42 | EF_BLESSING                    | Blessing
  43 | EF_INCAGIDEX                   | Dex + Agi Up
  44 | EF_SMOKE                       | Little Fog Smoke.
  45 | EF_FIREFLY                     | Faint Little Ball Things.
  46 | EF_SANDWIND                    | Sand Wind
  47 | EF_TORCH                       | Torch
  48 | EF_SPRAYPOND                   | Small Piece of Glass
  49 | EF_FIREHIT                     | Firebolt/Wall Hits
  50 | EF_FIRESPLASHHIT               | Spinning Fire Thing
  51 | EF_COLDHIT                     | Ice Elemental Hit
  52 | EF_WINDHIT                     | Wind Elemental Hit
  53 | EF_POISONHIT                   | Puff of Purpulish Smoke?
  54 | EF_BEGINSPELL2                 | Cast Initiation Aura (Water Element)
  55 | EF_BEGINSPELL3                 | Cast Initiation Aura (Fire Element)
  56 | EF_BEGINSPELL4                 | Cast Initiation Aura (Wind Element)
  57 | EF_BEGINSPELL5                 | Cast Initiation Aura (Earth Element)
  58 | EF_BEGINSPELL6                 | Cast Initiation Aura (Holy Element)
  59 | EF_BEGINSPELL7                 | Cast Initiation Aura (Poison Element)
  60 | EF_LOCKON                      | Cast target circle
  61 | EF_WARPZONE                    | Old Warp Portal (NPC Warp, unused)
  62 | EF_SIGHTRASHER                 | Sight Trasher
  63 | EF_BARRIER                     | Moonlight Sphere
  64 | EF_ARROWSHOT                   | Something Like Puruple/Yellow Light Bullet
  65 | EF_INVENOM                     | Something Like Absorb of Power
  66 | EF_CURE                        | Cure
  67 | EF_PROVOKE                     | Provoke
  68 | EF_MVP                         | MVP Banner
  69 | EF_SKIDTRAP                    | Skid Trap
  70 | EF_BRANDISHSPEAR               | Brandish Spear
  71 | EF_CONE                        | Spiral White balls
  72 | EF_SPHERE                      | Bigger Spiral White balls
  73 | EF_BOWLINGBASH                 | Blue/White Small Aura
  74 | EF_ICEWALL                     | Ice Wall
  75 | EF_GLORIA                      | Gloria
  76 | EF_MAGNIFICAT                  | Magnificat
  77 | EF_RESURRECTION                | Resurrection
  78 | EF_RECOVERY                    | Status Recovery
  79 | EF_EARTHSPIKE                  | Earth Spike
  80 | EF_SPEARBMR                    | Spear Boomerang
  81 | EF_PIERCE                      | Skill hit
  82 | EF_TURNUNDEAD                  | Turn Undead
  83 | EF_SANCTUARY                   | Sanctuary
  84 | EF_IMPOSITIO                   | Impositio Manus
  85 | EF_LEXAETERNA                  | Lex Aeterna
  86 | EF_ASPERSIO                    | Aspersio
  87 | EF_LEXDIVINA                   | Lex Divina
  88 | EF_SUFFRAGIUM                  | Suffragium
  89 | EF_STORMGUST                   | Storm Gust
  90 | EF_LORD                        | Lord of Vermilion
  91 | EF_BENEDICTIO                  | B. S. Sacramenti
  92 | EF_METEORSTORM                 | Meteor Storm
  93 | EF_YUFITEL                     | Jupitel Thunder (Ball)
  94 | EF_YUFITELHIT                  | Jupitel Thunder (Hit)
  95 | EF_QUAGMIRE                    | Quagmire
  96 | EF_FIREPILLAR                  | Fire Pillar
  97 | EF_FIREPILLARBOMB              | Fire Pillar/Land Mine hit
  98 | EF_HASTEUP                     | Adrenaline Rush
  99 | EF_FLASHER                     | Flasher Trap
 100 | EF_REMOVETRAP                  | Yellow ball fountain
 101 | EF_REPAIRWEAPON                | Weapon Repair
 102 | EF_CRASHEARTH                  | Hammerfall
 103 | EF_PERFECTION                  | Weapon Perfection
 104 | EF_MAXPOWER                    | Maximize Power
 105 | EF_BLASTMINE                   | (nothing)
 106 | EF_BLASTMINEBOMB               | Blast Mine Trap
 107 | EF_CLAYMORE                    | Claymore Trap
 108 | EF_FREEZING                    | Freezing Trap
 109 | EF_BUBBLE                      | Bailaban Blue bubble Map Effect
 110 | EF_GASPUSH                     | Trap Used by Giearth
 111 | EF_SPRINGTRAP                  | Spring Trap
 112 | EF_KYRIE                       | Kyrie Eleison
 113 | EF_MAGNUS                      | Magnus Exorcismus
 114 | EF_BOTTOM                      | Old Magnus Exorcismus Map Unit (unused)
 115 | EF_BLITZBEAT                   | Blitz Beat
 116 | EF_WATERBALL                   | Fling Watersphere
 117 | EF_WATERBALL2                  | Waterball
 118 | EF_FIREIVY                     | Fling Firesphere
 119 | EF_DETECTING                   | Detect
 120 | EF_CLOAKING                    | Cloaking
 121 | EF_SONICBLOW                   | Sonic Blow (Part 1/2)
 122 | EF_SONICBLOWHIT                | Multi hit effect
 123 | EF_GRIMTOOTH                   | Grimtooth Cast
 124 | EF_VENOMDUST                   | Venom Dust
 125 | EF_ENCHANTPOISON               | Enchant Poison
 126 | EF_POISONREACT                 | Poison React
 127 | EF_POISONREACT2                | Small Posion React
 128 | EF_OVERTHRUST                  | Over Thrust
 129 | EF_SPLASHER                    | Venom Splasher Explosion
 130 | EF_TWOHANDQUICKEN              | Two-Hand Quicken
 131 | EF_AUTOCOUNTER                 | Auto-Counter Hit
 132 | EF_GRIMTOOTHATK                | Grimtooth Hit
 133 | EF_FREEZE                      | Ice Effect (Used by NPCs)
 134 | EF_FREEZED                     | Ice Effect (Used by NPCs)
 135 | EF_ICECRASH                    | Ice Effect (Used by NPCs)
 136 | EF_SLOWPOISON                  | Slow Poison
 137 | EF_BOTTOM2                     | Old Sanctuary Map Unit (unused)
 138 | EF_FIREPILLARON                | Fire pillar
 139 | EF_SANDMAN                     | Sandman Trap
 140 | EF_REVIVE                      | Ressurection Aura
 141 | EF_PNEUMA                      | Pneuma
 142 | EF_HEAVENSDRIVE                | Heaven's Drive
 143 | EF_SONICBLOW2                  | Sonic Blow (Part 2/2)
 144 | EF_BRANDISH2                   | Brandish Spear Pre-Hit Effect
 145 | EF_SHOCKWAVE                   | Shockwave Trap
 146 | EF_SHOCKWAVEHIT                | Shockwave Trap Hit
 147 | EF_EARTHHIT                    | Pierce Hit
 148 | EF_PIERCESELF                  | Pierce Cast Animation
 149 | EF_BOWLINGSELF                 | Bowling Bash
 150 | EF_SPEARSTABSELF               | Pierce Cast Animation
 151 | EF_SPEARBMRSELF                | Spear Boomerang Cast
 152 | EF_HOLYHIT                     | Turn Undead
 153 | EF_CONCENTRATION               | Increase Concentration
 154 | EF_REFINEOK                    | Refine Success
 155 | EF_REFINEFAIL                  | Refine Fail
 156 | EF_JOBCHANGE                   | jobchange.str not found error
 157 | EF_LVUP                        | levelup.str not found error
 158 | EF_JOBLVUP                     | Job Level Up
 159 | EF_TOPRANK                     | PvP circle
 160 | EF_PARTY                       | PvP Party Circle
 161 | EF_RAIN                        | (Nothing)
 162 | EF_SNOW                        | Snow
 163 | EF_SAKURA                      | White Sakura Leaves
 164 | EF_STATUS_STATE                | (Nothing)
 165 | EF_BANJJAKII                   | Comodo Fireworks Ball
 166 | EF_MAKEBLUR                    | Energy Coat (Visual Effect)
 167 | EF_TAMINGSUCCESS               | (Nothing)
 168 | EF_TAMINGFAILED                | (Nothing)
 169 | EF_ENERGYCOAT                  | Energy Coat Animation
 170 | EF_CARTREVOLUTION              | Cart Revolution
 171 | EF_VENOMDUST2                  | Venom Dust Map Unit
 172 | EF_CHANGEDARK                  | Change Element (Dark)
 173 | EF_CHANGEFIRE                  | Change Element (Fire)
 174 | EF_CHANGECOLD                  | Change Element (Water)
 175 | EF_CHANGEWIND                  | Change Element (Wind)
 176 | EF_CHANGEFLAME                 | Change Element (Fire)
 177 | EF_CHANGEEARTH                 | Change Element (Earth)
 178 | EF_CHAINGEHOLY                 | Change Element (Holy)
 179 | EF_CHANGEPOISON                | Change Element (Poison)
 180 | EF_HITDARK                     | Darkness Attack
 181 | EF_MENTALBREAK                 | Mental Breaker
 182 | EF_MAGICALATTHIT               | Magical Hit
 183 | EF_SUI_EXPLOSION               | Self Destruction
 184 | EF_DARKATTACK                  | (Nothing)
 185 | EF_SUICIDE                     | (Nothing)
 186 | EF_COMBOATTACK1                | Combo Attack 1
 187 | EF_COMBOATTACK2                | Combo Attack 2
 188 | EF_COMBOATTACK3                | Combo Attack 3
 189 | EF_COMBOATTACK4                | Combo Attack 4
 190 | EF_COMBOATTACK5                | Combo Attack 5
 191 | EF_GUIDEDATTACK                | Guided Attack
 192 | EF_POISONATTACK                | Poison Attack
 193 | EF_SILENCEATTACK               | Silence Attack
 194 | EF_STUNATTACK                  | Stun Attack
 195 | EF_PETRIFYATTACK               | Petrify Attack
 196 | EF_CURSEATTACK                 | Curse Attack
 197 | EF_SLEEPATTACK                 | Sleep Attack
 198 | EF_TELEKHIT                    | (Nothing)
 199 | EF_PONG                        | Small Popping Bubble Map Effect
 200 | EF_LEVEL99                     | Normal level 99 Aura (Middle)
 201 | EF_LEVEL99_2                   | Normal level 99 Aura (Bottom)
 202 | EF_LEVEL99_3                   | Lv 99 Aura Bubble
 203 | EF_GUMGANG                     | Fury (Visual Effect)
 204 | EF_POTION1                     | Red Herb/Potion
 205 | EF_POTION2                     | Orange Potion
 206 | EF_POTION3                     | Yellow Herb/Potion
 207 | EF_POTION4                     | White Herb/Potion
 208 | EF_POTION5                     | Blue Herb/Potion
 209 | EF_POTION6                     | Green Herb/Potion
 210 | EF_POTION7                     | Yellow Circle Healing Effect
 211 | EF_POTION8                     | Blue Circle Healing Effect
 212 | EF_DARKBREATH                  | Dark Breath
 213 | EF_DEFFENDER                   | Defender
 214 | EF_KEEPING                     | Keeping
 215 | EF_SUMMONSLAVE                 | Summon Slave
 216 | EF_BLOODDRAIN                  | Blood Drain
 217 | EF_ENERGYDRAIN                 | Energy Drain
 218 | EF_POTION_CON                  | Concentration Potion
 219 | EF_POTION_                     | Awakening Potion
 220 | EF_POTION_BERSERK              | Berserk Potion
 221 | EF_POTIONPILLAR                | Intense light beam
 222 | EF_DEFENDER                    | Defender (Crusader)
 223 | EF_GANBANTEIN                  | Holy Cast Aura
 224 | EF_WIND                        | Wind (Map effect)
 225 | EF_VOLCANO                     | Volcano casting effect
 226 | EF_GRANDCROSS                  | Grand Cross Effect
 227 | EF_INTIMIDATE                  | Snatch
 228 | EF_CHOOKGI                     | (Nothing)
 229 | EF_CLOUD                       | (Nothing)
 230 | EF_CLOUD2                      | (Nothing)
 231 | EF_MAPPILLAR                   | Map Light Pillar Animation 1
 232 | EF_LINELINK                    | Sacrifice (Visual Effect)
 233 | EF_CLOUD3                      | Fog
 234 | EF_SPELLBREAKER                | Spell Breaker
 235 | EF_DISPELL                     | Dispell
 236 | EF_DELUGE                      | Deluge Cast Aura
 237 | EF_VIOLENTGALE                 | Violent Gale Cast Aura
 238 | EF_LANDPROTECTOR               | Magnetic Earth Cast Aura
 239 | EF_BOTTOM_VO                   | Volcano (Visual Effect)
 240 | EF_BOTTOM_DE                   | Deluge (Visual Effect)
 241 | EF_BOTTOM_VI                   | Violent Gale (Visual Effect)
 242 | EF_BOTTOM_LA                   | Magnetic Earth (Visual Effect)
 243 | EF_FASTMOVE                    | (Invalid)
 244 | EF_MAGICROD                    | Magic Rod
 245 | EF_HOLYCROSS                   | Holy Cross
 246 | EF_SHIELDCHARGE                | Shield Charge
 247 | EF_MAPPILLAR2                  | Map Light Pillar Animation 2
 248 | EF_PROVIDENCE                  | Resistant Souls
 249 | EF_SHIELDBOOMERANG             | Shield Boomerang
 250 | EF_SPEARQUICKEN                | Spear Quicken
 251 | EF_DEVOTION                    | Devotion
 252 | EF_REFLECTSHIELD               | Reflect Shield
 253 | EF_ABSORBSPIRITS               | Absorb Spirit Spheres
 254 | EF_STEELBODY                   | Mental Strength (Visual Effect)
 255 | EF_FLAMELAUNCHER               | Elemental Endow (Fire)
 256 | EF_FROSTWEAPON                 | Elemental Endow (Water)
 257 | EF_LIGHTNINGLOADER             | Elemental Endow (Wind)
 258 | EF_SEISMICWEAPON               | Elemental Endow (Earth)
 259 | EF_MAPPILLAR3                  | Map Light Pillar Animation 3
 260 | EF_MAPPILLAR4                  | Map Light Pillar Animation 4
 261 | EF_GUMGANG2                    | Fury Cast Animation
 262 | EF_TEIHIT1                     | Raging Quadruple Blow
 263 | EF_GUMGANG3                    | Raging Quadruple Blow 2
 264 | EF_TEIHIT2                     | (Nothing)
 265 | EF_TANJI                       | Throw Spirit Sphere
 266 | EF_TEIHIT1X                    | Raging Quadruple Blow 3
 267 | EF_CHIMTO                      | Occult Impaction
 268 | EF_STEALCOIN                   | Steal Coin
 269 | EF_STRIPWEAPON                 | Divest Weapon
 270 | EF_STRIPSHIELD                 | Divest Shield
 271 | EF_STRIPARMOR                  | Divest Armor
 272 | EF_STRIPHELM                   | Divest Helm
 273 | EF_CHAINCOMBO                  | Raging Quadruple Blow 4
 274 | EF_RG_COIN                     | Steal Coin Animation
 275 | EF_BACKSTAP                    | Back Stab Animation
 276 | EF_TEIHIT3                     | Raging Thrust
 277 | EF_BOTTOM_DISSONANCE           | Dissoance Map Unit
 278 | EF_BOTTOM_LULLABY              | Lullaby Map Unit
 279 | EF_BOTTOM_RICHMANKIM           | Mr Kim a Rich Man Map Unit
 280 | EF_BOTTOM_ETERNALCHAOS         | Eternal Chaos Map Unit
 281 | EF_BOTTOM_DRUMBATTLEFIELD      | A Drum on the Battlefield Map Unit
 282 | EF_BOTTOM_RINGNIBELUNGEN       | The Ring Of Nibelungen Map Unit
 283 | EF_BOTTOM_ROKISWEIL            | Loki's Veil Map Unit
 284 | EF_BOTTOM_INTOABYSS            | Into the Abyss Map Unit
 285 | EF_BOTTOM_SIEGFRIED            | Invunerable Siegfriend Map Unit
 286 | EF_BOTTOM_WHISTLE              | A Wistle Map Unit
 287 | EF_BOTTOM_ASSASSINCROSS        | Assassin Cross of Sunset Map Unit
 288 | EF_BOTTOM_POEMBRAGI            | A Poem of Bragi Map Unit
 289 | EF_BOTTOM_APPLEIDUN            | The Apple Of Idun Map Unit
 290 | EF_BOTTOM_UGLYDANCE            | Ugly Dance Map Unit
 291 | EF_BOTTOM_HUMMING              | Humming Map Unit
 292 | EF_BOTTOM_DONTFORGETME         | Please don't Forget Me Map Unit
 293 | EF_BOTTOM_FORTUNEKISS          | Fortune's Kiss Map Unit
 294 | EF_BOTTOM_SERVICEFORYOU        | Service For You Map Unit
 295 | EF_TALK_FROSTJOKE              | Frost Joke
 296 | EF_TALK_SCREAM                 | Scream
 297 | EF_POKJUK                      | Fire Works (Visual Effect)
 298 | EF_THROWITEM                   | Acid Terror Animnation
 299 | EF_THROWITEM2                  | (Nothing)
 300 | EF_CHEMICALPROTECTION          | Chemical Protection
 301 | EF_POKJUK_SOUND                | Fire Works (Sound Effect)
 302 | EF_DEMONSTRATION               | Bomb
 303 | EF_CHEMICAL2                   | (Unused)
 304 | EF_TELEPORTATION2              | Teleportation Animation
 305 | EF_PHARMACY_OK                 | Pharmacy Success
 306 | EF_PHARMACY_FAIL               | Pharmacy Failed
 307 | EF_FORESTLIGHT                 | Forest Light 1
 308 | EF_THROWITEM3                  | Throw Stone
 309 | EF_FIRSTAID                    | First Aid
 310 | EF_SPRINKLESAND                | Sprinkle Sand
 311 | EF_LOUD                        | Crazy Uproar
 312 | EF_HEAL                        | Heal Effect
 313 | EF_HEAL2                       | Heal Effect 2
 314 | EF_EXIT2                       | Old Map Exit effect (Unused)
 315 | EF_GLASSWALL2                  | Safety Wall
 316 | EF_READYPORTAL2                | Warp Portal Animation 1
 317 | EF_PORTAL2                     | Warp Portal Animation 2
 318 | EF_BOTTOM_MAG                  | Magnus Exorcisimus Map Unit
 319 | EF_BOTTOM_SANC                 | Sanctuary Map Unit
 320 | EF_HEAL3                       | Offensive Heal
 321 | EF_WARPZONE2                   | Warp NPC
 322 | EF_FORESTLIGHT2                | Forest Light 2
 323 | EF_FORESTLIGHT3                | Forest Light 3
 324 | EF_FORESTLIGHT4                | Forest Light 4
 325 | EF_HEAL4                       | Heal Effect 4
 326 | EF_FOOT                        | Chase Walk Left Foot
 327 | EF_FOOT2                       | Chse Walk Right Foot
 328 | EF_BEGINASURA                  | Monk Asura Strike
 329 | EF_TRIPLEATTACK                | Triple Strike
 330 | EF_HITLINE                     | Combo Finish
 331 | EF_HPTIME                      | Natural HP Regeneration
 332 | EF_SPTIME                      | Natural SP Regeneration
 333 | EF_MAPLE                       | Autumn Leaves
 334 | EF_BLIND                       | Blind
 335 | EF_POISON                      | Poison
 336 | EF_GUARD                       | Kyrie Eleison/Parrying Shield
 337 | EF_JOBLVUP50                   | Class Change
 338 | EF_ANGEL2                      | Super Novice/Taekwon Level Up Angel
 339 | EF_MAGNUM2                     | Spiral Pierce
 340 | EF_CALLZONE                    | (Nothing)
 341 | EF_PORTAL3                     | Wedding Warp Portal
 342 | EF_COUPLECASTING               | Wedding Skill
 343 | EF_HEARTCASTING                | Another Merry Skill
 344 | EF_ENTRY2                      | Character map entry effect
 345 | EF_SAINTWING                   | Wings (Animated)
 346 | EF_SPHEREWIND                  | Like Moonlight But Blue
 347 | EF_COLORPAPER                  | Wedding Ceremony
 348 | EF_LIGHTSPHERE                 | Like 1000 Blade trepassing
 349 | EF_WATERFALL                   | Waterfall (Horizonatal)
 350 | EF_WATERFALL_90                | Waterfall (Vertical)
 351 | EF_WATERFALL_SMALL             | Small Waterfall (Horizonatal)
 352 | EF_WATERFALL_SMALL_90          | Small Waterfall (Vertical)
 353 | EF_WATERFALL_T2                | Dark Waterfall (Horizonatal)
 354 | EF_WATERFALL_T2_90             | Dark Waterfall (Vertical)
 355 | EF_WATERFALL_SMALL_T2          | Dark Small Waterfall (Horizonatal)
 356 | EF_WATERFALL_SMALL_T2_90       | Dark Small Waterfall (Vertical)
 357 | EF_MINI_TETRIS                 | (Nothing)
 358 | EF_GHOST                       | Niflheim Ghost
 359 | EF_BAT                         | Niflheim Bat Slow
 360 | EF_BAT2                        | Niflheim Bat Fast
 361 | EF_SOULBREAKER                 | Soul Destroyer
 362 | EF_LEVEL99_4                   | Trancendant Level 99 Aura 1
 363 | EF_VALLENTINE                  | Valentine Day Heart With Wings
 364 | EF_VALLENTINE2                 | Valentine Day Heart
 365 | EF_PRESSURE                    | Gloria Domini
 366 | EF_BASH3D                      | Martyr's Reckoning
 367 | EF_AURABLADE                   | Aura Blade
 368 | EF_REDBODY                     | Berserk
 369 | EF_LKCONCENTRATION             | Concentration
 370 | EF_BOTTOM_GOSPEL               | Gospel Map Unit
 371 | EF_ANGEL                       | Level Up
 372 | EF_DEVIL                       | Death
 373 | EF_DRAGONSMOKE                 | House Smoke
 374 | EF_BOTTOM_BASILICA             | Basilica
 375 | EF_ASSUMPTIO                   | Assumptio (Visual Effect)
 376 | EF_HITLINE2                    | Palm Strike
 377 | EF_BASH3D2                     | Matyr's Reckoning 2
 378 | EF_ENERGYDRAIN2                | Soul Drain (1st Part)
 379 | EF_TRANSBLUEBODY               | Soul Drain (2nd Part)
 380 | EF_MAGICCRASHER                | Magic Crasher
 381 | EF_LIGHTSPHERE2                | Blue Starburst (Unknown use)
 382 | EF_LIGHTBLADE                  | (Nothing)
 383 | EF_ENERGYDRAIN3                | Health Conversion
 384 | EF_LINELINK2                   | Soul Change (Sound Effect)
 385 | EF_LINKLIGHT                   | Soul Change (Visual Effect)
 386 | EF_TRUESIGHT                   | True Sight
 387 | EF_FALCONASSAULT               | Falcon Assault
 388 | EF_TRIPLEATTACK2               | Focused Arrow Strike (Sound Effect)
 389 | EF_PORTAL4                     | Wind Walk
 390 | EF_MELTDOWN                    | Shattering Strike
 391 | EF_CARTBOOST                   | Cart Boost
 392 | EF_REJECTSWORD                 | Reject Sword
 393 | EF_TRIPLEATTACK3               | Arrow Vulcan
 394 | EF_SPHEREWIND2                 | Sheltering Bliss
 395 | EF_LINELINK3                   | Marionette Control (Sound Effect)
 396 | EF_PINKBODY                    | Marionette Control (Visual Effect)
 397 | EF_LEVEL99_5                   | Trancended 99 Aura (Middle)
 398 | EF_LEVEL99_6                   | Trancended 99 Aura (Bottom)
 399 | EF_BASH3D3                     | Head Crush
 400 | EF_BASH3D4                     | Joint Beat
 401 | EF_NAPALMVALCAN                | Napalm Vulcan Sound
 402 | EF_PORTAL5                     | Dangerous Soul Collect
 403 | EF_MAGICCRASHER2               | Mind Breaker
 404 | EF_BOTTOM_SPIDER               | Fiber Lock
 405 | EF_BOTTOM_FOGWALL              | Wall Of Fog
 406 | EF_SOULBURN                    | Soul Burn
 407 | EF_SOULCHANGE                  | Soul Change
 408 | EF_BABY                        | Mom, Dad, I love you! (Baby Skill)
 409 | EF_SOULBREAKER2                | Meteor Assault
 410 | EF_RAINBOW                     | Rainbow
 411 | EF_PEONG                       | Leap
 412 | EF_TANJI2                      | Like Throw Spirit Sphere
 413 | EF_PRESSEDBODY                 | Axe Kick
 414 | EF_SPINEDBODY                  | Round Kick
 415 | EF_KICKEDBODY                  | Counter Kick
 416 | EF_AIRTEXTURE                  | (Nothing)
 417 | EF_HITBODY                     | Flash
 418 | EF_DOUBLEGUMGANG               | Warmth Lightning
 419 | EF_REFLECTBODY                 | Kaite (Visual Effect)
 420 | EF_BABYBODY                    | Eswoo (Small) (Visual Effect)
 421 | EF_BABYBODY2                   | Eswoo (Alt. Small) (Visual Effect)
 422 | EF_GIANTBODY                   | Eswoo (Normal) (Visual Effect)
 423 | EF_GIANTBODY2                  | Eswoo (Alt. Normal) (Visual Effect)
 424 | EF_ASURABODY                   | Spirit Link (Visual Effect)
 425 | EF_4WAYBODY                    | Esma Hit (Visual Effect)
 426 | EF_QUAKEBODY                   | Sprint Collision (Visual Effect)
 427 | EF_ASURABODY_MONSTER           | (Nothing)
 428 | EF_HITLINE3                    | (Nothing)
 429 | EF_HITLINE4                    | Taekwon Kick Hit 1
 430 | EF_HITLINE5                    | Taekwon Kick Hit 2
 431 | EF_HITLINE6                    | Taekwon Kick Hit 3
 432 | EF_ELECTRIC                    | Solar, Lunar and Stellar Perception (Visual Effect)
 433 | EF_ELECTRIC2                   | Solar, Lunar and Stellar Opposition (Visual Effect)
 434 | EF_HITLINE7                    | Taekwon Kick Hit 4
 435 | EF_STORMKICK                   | Whirlwind Kick
 436 | EF_HALFSPHERE                  | White Barrier (Unused)
 437 | EF_ATTACKENERGY                | White barrier 2 (Unused)
 438 | EF_ATTACKENERGY2               | Kaite Reflect Animation
 439 | EF_CHEMICAL3                   | Flying Side Kick
 440 | EF_ASSUMPTIO2                  | Assumptio (Animation)
 441 | EF_BLUECASTING                 | Comfort Skills Cast Aura
 442 | EF_RUN                         | Foot Prints caused by Sprint.
 443 | EF_STOPRUN                     | (Nothing)
 444 | EF_STOPEFFECT                  | Sprint Stop Animation
 445 | EF_JUMPBODY                    | High Jump (Jump)
 446 | EF_LANDBODY                    | High Jump (Return Down)
 447 | EF_FOOT3                       | Running Left Foot
 448 | EF_FOOT4                       | Running Right Foot
 449 | EF_TAE_READY                   | KA-Spell (1st Part)
 450 | EF_GRANDCROSS2                 | Darkcross
 451 | EF_SOULSTRIKE2                 | Dark Strike
 452 | EF_YUFITEL2                    | Something Like Jupitel Thunder
 453 | EF_NPC_STOP                    | Paralized
 454 | EF_DARKCASTING                 | Like Blind
 455 | EF_GUMGANGNPC                  | Another Warmth Lightning
 456 | EF_AGIUP                       | Power Up
 457 | EF_JUMPKICK                    | Flying Side Kick (2nd Part)
 458 | EF_QUAKEBODY2                  | Running/Sprint (running into a wall)
 459 | EF_STORMKICK1                  | Brown tornado that spins sprite (unused)
 460 | EF_STORMKICK2                  | Green tornado (unused)
 461 | EF_STORMKICK3                  | Blue tornado (unused)
 462 | EF_STORMKICK4                  | Kaupe Dodge Effect
 463 | EF_STORMKICK5                  | Kaupe Dodge Effect
 464 | EF_STORMKICK6                  | White tornado (unused)
 465 | EF_STORMKICK7                  | Purple tornado (unused)
 466 | EF_SPINEDBODY2                 | Another Round Kick
 467 | EF_BEGINASURA1                 | Warm/Mild Wind (Earth)
 468 | EF_BEGINASURA2                 | Warm/Mild Wind (Wind)
 469 | EF_BEGINASURA3                 | Warm/Mild Wind (Water)
 470 | EF_BEGINASURA4                 | Warm/Mild Wind (Fire)
 471 | EF_BEGINASURA5                 | Warm/Mild Wind (Undead)
 472 | EF_BEGINASURA6                 | Warm/Mild Wind (Shadow)
 473 | EF_BEGINASURA7                 | Warm/Mild Wind (Holy)
 474 | EF_AURABLADE2                  | (Nothing)
 475 | EF_DEVIL1                      | Demon of The Sun Moon And Stars (Level 1)
 476 | EF_DEVIL2                      | Demon of The Sun Moon And Stars (Level 2)
 477 | EF_DEVIL3                      | Demon of The Sun Moon And Stars (Level 3)
 478 | EF_DEVIL4                      | Demon of The Sun Moon And Stars (Level 4)
 479 | EF_DEVIL5                      | Demon of The Sun Moon And Stars (Level 5)
 480 | EF_DEVIL6                      | Demon of The Sun Moon And Stars (Level 6)
 481 | EF_DEVIL7                      | Demon of The Sun Moon And Stars (Level 7)
 482 | EF_DEVIL8                      | Demon of The Sun Moon And Stars (Level 8)
 483 | EF_DEVIL9                      | Demon of The Sun Moon And Stars (Level 9)
 484 | EF_DEVIL10                     | Demon of The Sun Moon And Stars (Level 10)
 485 | EF_DOUBLEGUMGANG2              | Mental Strength Lightning but White
 486 | EF_DOUBLEGUMGANG3              | Mental Strength Lightning
 487 | EF_BLACKDEVIL                  | Demon of The Sun Moon And Stars Ground Effect
 488 | EF_FLOWERCAST                  | Comfort Skills
 489 | EF_FLOWERCAST2                 | (Nothing)
 490 | EF_FLOWERCAST3                 | (Nothing)
 491 | EF_MOCHI                       | Element Potions
 492 | EF_LAMADAN                     | Cooking Foods
 493 | EF_EDP                         | Enchant Deadly Poison
 494 | EF_SHIELDBOOMERANG2            | Throwing Tomahawk
 495 | EF_RG_COIN2                    | Full Strip Sound
 496 | EF_GUARD2                      | Preserve
 497 | EF_SLIM                        | Twilight Alchemy 1
 498 | EF_SLIM2                       | Twilight Alchemy 2
 499 | EF_SLIM3                       | Twilight Alchemy 3
 500 | EF_CHEMICALBODY                | Player Become Blue with Blue Aura
 501 | EF_CASTSPIN                    | Chase Walk Animation
 502 | EF_PIERCEBODY                  | Player Become Yellow with Yellow Aura
 503 | EF_SOULLINK                    | Soul Link Word
 504 | EF_CHOOKGI2                    | (Nothing)
 505 | EF_MEMORIZE                    | Memorize
 506 | EF_SOULLIGHT                   | (Nothing)
 507 | EF_MAPAE                       | Authoritative Badge
 508 | EF_ITEMPOKJUK                  | Fire Cracker
 509 | EF_05VAL                       | Valentine Day Hearth (Wings)
 510 | EF_BEGINASURA11                | Champion Asura Strike
 511 | EF_NIGHT                       | (Nothing)
 512 | EF_CHEMICAL2DASH               | Chain Crush Combo
 513 | EF_GROUNDSAMPLE                | Area Cast
 514 | EF_GI_EXPLOSION                | Really Big Circle
 515 | EF_CLOUD4                      | Einbroch Fog
 516 | EF_CLOUD5                      | Airship Cloud
 517 | EF_BOTTOM_HERMODE              | (Nothing)
 518 | EF_CARTTER                     | Cart Termination
 519 | EF_ITEMFAST                    | Speed Down Potion
 520 | EF_SHIELDBOOMERANG3            | Shield Bumerang
 521 | EF_DOUBLECASTBODY              | Player Become Red with Red Aura
 522 | EF_GRAVITATION                 | Gravitation Field
 523 | EF_TAROTCARD1                  | Tarot Card of Fate (The Fool)
 524 | EF_TAROTCARD2                  | Tarot Card of Fate (The Magician)
 525 | EF_TAROTCARD3                  | Tarot Card of Fate (The High Priestess)
 526 | EF_TAROTCARD4                  | Tarot Card of Fate (The Chariot)
 527 | EF_TAROTCARD5                  | Tarot Card of Fate (Strength)
 528 | EF_TAROTCARD6                  | Tarot Card of Fate (The Lovers)
 529 | EF_TAROTCARD7                  | Tarot Card of Fate (The Wheel of Fortune)
 530 | EF_TAROTCARD8                  | Tarot Card of Fate (The Hanged Man)
 531 | EF_TAROTCARD9                  | Tarot Card of Fate (Death)
 532 | EF_TAROTCARD10                 | Tarot Card of Fate (Temperance)
 533 | EF_TAROTCARD11                 | Tarot Card of Fate (The Devil)
 534 | EF_TAROTCARD12                 | Tarot Card of Fate (The Tower)
 535 | EF_TAROTCARD13                 | Tarot Card of Fate (The Star)
 536 | EF_TAROTCARD14                 | Tarot Card of Fate (The Sun)
 537 | EF_ACIDDEMON                   | Acid Demonstration
 538 | EF_GREENBODY                   | Player Become Green with Green Aura
 539 | EF_THROWITEM4                  | Throw Random Bottle
 540 | EF_BABYBODY_BACK               | Instant Small->Normal
 541 | EF_THROWITEM5                  | (Nothing)
 542 | EF_BLUEBODY                    | KA-Spell (1st Part)
 543 | EF_HATED                       | Kahii
 544 | EF_REDLIGHTBODY                | Warmth Red Sprite
 545 | EF_RO2YEAR                     | Sound And... PUFF Client Crash :P
 546 | EF_SMA_READY                   | Kaupe
 547 | EF_STIN                        | Estin
 548 | EF_RED_HIT                     | Instant Red Sprite
 549 | EF_BLUE_HIT                    | Instant Blue Sprite
 550 | EF_QUAKEBODY3                  | Another Effect like Running Hit
 551 | EF_SMA                         | Effect Like Estun but with Circle
 552 | EF_SMA2                        | (Nothing)
 553 | EF_STIN2                       | Esma
 554 | EF_HITTEXTURE                  | Large White Cloud
 555 | EF_STIN3                       | Estun
 556 | EF_SMA3                        | (Nothing)
 557 | EF_BLUEFALL                    | Juperos Energy Waterfall (Horizontal)
 558 | EF_BLUEFALL_90                 | Juperos Energy Waterfall (Vertical)
 559 | EF_FASTBLUEFALL                | Juperos Energy Waterfall Fast (Horizontal)
 560 | EF_FASTBLUEFALL_90             | Juperos Energy Waterfall Fast (Vertical)
 561 | EF_BIG_PORTAL                  | Juperos Warp
 562 | EF_BIG_PORTAL2                 | Juperos Warp
 563 | EF_SCREEN_QUAKE                | Earthquake Effect (Juperos Elevator)
 564 | EF_HOMUNCASTING                | Wedding Cast
 565 | EF_HFLIMOON1                   | Filir Moonlight Lvl 1
 566 | EF_HFLIMOON2                   | Filir Moonlight Lvl 2
 567 | EF_HFLIMOON3                   | Filir Moonlight Lvl 3
 568 | EF_HO_UP                       | Another Job Level Up
 569 | EF_HAMIDEFENCE                 | Amistr Bulwark
 570 | EF_HAMICASTLE                  | Amistr Castling
 571 | EF_HAMIBLOOD                   | Amistr Bloodlust
 572 | EF_HATED2                      | Warmth Soul
 573 | EF_TWILIGHT1                   | Twilight Alchemy 1
 574 | EF_TWILIGHT2                   | Twilight Alchemy 2
 575 | EF_TWILIGHT3                   | Twilight Alchemy 3
 576 | EF_ITEM_THUNDER                | Box Effect (Thunder)
 577 | EF_ITEM_CLOUD                  | Box Effect (Cloud)
 578 | EF_ITEM_CURSE                  | Box Effect (Curse)
 579 | EF_ITEM_ZZZ                    | Box Effect (Sleep)
 580 | EF_ITEM_RAIN                   | Box Effect (Rain)
 581 | EF_ITEM_LIGHT                  | Box Effect (Sunlight)
 582 | EF_ANGEL3                      | Another Super Novice/Taekwon Angel
 583 | EF_M01                         | Warmth Hit
 584 | EF_M02                         | Full Buster
 585 | EF_M03                         | 5 Medium Size Explosion
 586 | EF_M04                         | Somatology Lab Mobs Aura
 587 | EF_M05                         | Big Purple Flame
 588 | EF_M06                         | Little Red Flame
 589 | EF_M07                         | Eswoo
 590 | EF_KAIZEL                      | Running Stop
 591 | EF_KAAHI                       | (Nothing)
 592 | EF_CLOUD6                      | Thanatos Tower Bloody Clouds
 593 | EF_FOOD01                      | Food Effect (STR)
 594 | EF_FOOD02                      | Food Effect (INT)
 595 | EF_FOOD03                      | Food Effect (VIT)
 596 | EF_FOOD04                      | Food Effect (AGI)
 597 | EF_FOOD05                      | Food Effect (DEX)
 598 | EF_FOOD06                      | Food Effect (LUK)
 599 | EF_SHRINK                      | Cast Time Sound and Flashing Animation on Player
 600 | EF_THROWITEM6                  | Throw Venom Knife
 601 | EF_SIGHT2                      | Sight Blaster
 602 | EF_QUAKEBODY4                  | Close Confine (Grab Effect)
 603 | EF_FIREHIT2                    | Spinning fire ball (like 50, but smaller)
 604 | EF_NPC_STOP2                   | Close Confine (Ground Effect)
 605 | EF_NPC_STOP2_DEL               | (Nothing)
 606 | EF_FVOICE                      | Pang Voice (Visual Effect)
 607 | EF_WINK                        | Wink of Charm (Visual Effect)
 608 | EF_COOKING_OK                  | Cooking Success
 609 | EF_COOKING_FAIL                | Cooking Failed
 610 | EF_TEMP_OK                     | Success
 611 | EF_TEMP_FAIL                   | Failed
 612 | EF_HAPGYEOK                    | Korean Words and /no1 Emoticon
 613 | EF_THROWITEM7                  | Throw Shuriken
 614 | EF_THROWITEM8                  | Throw Kunai
 615 | EF_THROWITEM9                  | Throw Fumma Shuriken
 616 | EF_THROWITEM10                 | Throw Money
 617 | EF_BUNSINJYUTSU                | Illusionary Shadow
 618 | EF_KOUENKA                     | Crimson Fire Bolossom
 619 | EF_HYOUSENSOU                  | Lightning Spear Of Ice
 620 | EF_BOTTOM_SUITON               | Water Escape Technique
 621 | EF_STIN4                       | Wind Blade
 622 | EF_THUNDERSTORM2               | Lightning Crash
 623 | EF_CHEMICAL4                   | Piercing Shot
 624 | EF_STIN5                       | Kamaitachi
 625 | EF_MADNESS_BLUE                | Madness Canceller
 626 | EF_MADNESS_RED                 | Adjustment
 627 | EF_RG_COIN3                    | Disarm (Sound Effect)
 628 | EF_BASH3D5                     | Dust
 629 | EF_CHOOKGI3                    | (Nothing)
 630 | EF_KIRIKAGE                    | Shadow Slash
 631 | EF_TATAMI                      | Reverse Tatami Map Unit
 632 | EF_KASUMIKIRI                  | Mist Slash
 633 | EF_ISSEN                       | Final Strike
 634 | EF_KAEN                        | Crimson Fire Formation
 635 | EF_BAKU                        | Dragon Fire Formation
 636 | EF_HYOUSYOURAKU                | Falling Ice Pillar
 637 | EF_DESPERADO                   | Desperado
 638 | EF_LIGHTNING_S                 | Ground Drift Grenade
 639 | EF_BLIND_S                     | Ground Drift Grenade
 640 | EF_POISON_S                    | Ground Drift Grenade
 641 | EF_FREEZING_S                  | Ground Drift Grenade
 642 | EF_FLARE_S                     | Ground Drift Grenade
 643 | EF_RAPIDSHOWER                 | Rapid Shower
 644 | EF_MAGICALBULLET               | Magic Bullet
 645 | EF_SPREADATTACK                | Spread Attack
 646 | EF_TRACKCASTING                | Tracking (Shown While Casting)
 647 | EF_TRACKING                    | Tracking
 648 | EF_TRIPLEACTION                | Triple Action
 649 | EF_BULLSEYE                    | Bull's Eye
 650 | EF_MAP_MAGICZONE               | Ice Cave Level 4 Circle
 651 | EF_MAP_MAGICZONE2              | Ice Cave Level 4 Big Circle
 652 | EF_DAMAGE1                     | Like Regeneration Number but Red with a Sound
 653 | EF_DAMAGE1_2                   | Like Regeneration Number but Red
 654 | EF_DAMAGE1_3                   | Like Regeneration Number but Purple
 655 | EF_UNDEADBODY                  | Mobs Skill (Change Undead Element)
 656 | EF_UNDEADBODY_DEL              | Last animation before Change Undead Element finish
 657 | EF_GREEN_NUMBER                | (Nothing)
 658 | EF_BLUE_NUMBER                 | (Nothing)
 659 | EF_RED_NUMBER                  | (Nothing)
 660 | EF_PURPLE_NUMBER               | (Nothing)
 661 | EF_BLACK_NUMBER                | (Nothing)
 662 | EF_WHITE_NUMBER                | (Nothing)
 663 | EF_YELLOW_NUMBER               | (Nothing)
 664 | EF_PINK_NUMBER                 | (Nothing)
 665 | EF_BUBBLE_DROP                 | Little Blue Ball Falling From the Sky
 666 | EF_NPC_EARTHQUAKE              | Earthquake
 667 | EF_DA_SPACE                    | (Nothing)
 668 | EF_DRAGONFEAR                  | Dragonfear
 669 | EF_BLEEDING                    | Wide Bleeding
 670 | EF_WIDECONFUSE                 | Dragon fear (Visual Effect)
 671 | EF_BOTTOM_RUNNER               | The Japan Earth Symbol (like 'Seven Wind Lv1', but on the ground)
 672 | EF_BOTTOM_TRANSFER             | The Japan Wind Symbol (like 'Seven Wind Lv2', but on the ground)
 673 | EF_CRYSTAL_BLUE                | Map turns Blue (like Soul Link)
 674 | EF_BOTTOM_EVILLAND             | Evil Land Cell
 675 | EF_GUARD3                      | Like Parrying/Kyrie Eleison barrier but Yellow with small Cross in every barrier piece
 676 | EF_NPC_SLOWCAST                | Slow Casting
 677 | EF_CRITICALWOUND               | Critical Wounds/Bleeding Attack
 678 | EF_GREEN99_3                   | White 99 Aura Bubbles
 679 | EF_GREEN99_5                   | Green Aura (Middle)
 680 | EF_GREEN99_6                   | Green Aura (Bottom)
 681 | EF_MAPSPHERE                   | Dimensional Gorge Map Effect
 682 | EF_POK_LOVE                    | I Love You Banner
 683 | EF_POK_WHITE                   | Happy White Day Banner
 684 | EF_POK_VALEN                   | Happy Valentine Day Banner
 685 | EF_POK_BIRTH                   | Happy Birthday Banner
 686 | EF_POK_CHRISTMAS               | Merry Christmas Banner
 687 | EF_MAP_MAGICZONE3              | Cast Circle-Like effect 1
 688 | EF_MAP_MAGICZONE4              | Cast Circle-Like effect 2
 689 | EF_DUST                        | Endless Tower Map Effect
 690 | EF_TORCH_RED                   | Burning Flame (Red)
 691 | EF_TORCH_GREEN                 | Burning Flame (Green)
 692 | EF_MAP_GHOST                   | Unknown Aura Bubbles (Small ghosts)
 693 | EF_GLOW1                       | Translucent yellow circle
 694 | EF_GLOW2                       | Translucent green circle
 695 | EF_GLOW4                       | Rotating green light
 696 | EF_TORCH_PURPLE                | The same of 690 and 691 but Blue/Purple
 697 | EF_CLOUD7                      | (Nothing)
 698 | EF_CLOUD8                      | (Nothing)
 699 | EF_FLOWERLEAF                  | Fall of powder from the sky and raise of some leaf
 700 | EF_MAPSPHERE2                  | Big Colored Green Sphere.
 701 | EF_GLOW11                      | Huge Blue Sphere
 702 | EF_GLOW12                      | Little Colored Violet Sphere
 703 | EF_CIRCLELIGHT                 | Light Infiltration with fall of pownder
 704 | EF_ITEM315                     | Client Error (mobile_ef02.str)
 705 | EF_ITEM316                     | Client Error (mobile_ef01.str)
 706 | EF_ITEM317                     | Client Error (mobile_ef03.str)
 707 | EF_ITEM318                     | Client Crash :P
 708 | EF_STORM_MIN                   | Storm Gust (same as 89)
 709 | EF_POK_JAP                     | A Firework that split in 4 mini fireworks
 710 | EF_MAP_GREENLIGHT              | A Sphere like Effect 701 but Green, and a bit more larger
 711 | EF_MAP_MAGICWALL               | A big violet wall
 712 | EF_MAP_GREENLIGHT2             | A Little Flame Sphere
 713 | EF_YELLOWFLY1                  | A lot of Very Small and Yellow Sphere
 714 | EF_YELLOWFLY2                  | (Nothing)
 715 | EF_BOTTOM_BLUE                 | Little blue Basilica
 716 | EF_BOTTOM_BLUE2                | Same as 715
 717 | EF_WEWISH                      | Christmas Carol (copy of Angelus)
 718 | EF_FIREPILLARON2               | Judex (Visual Effect)
 719 | EF_FORESTLIGHT5                | Renovatio (light beam)
 720 | EF_SOULBREAKER3                | Yellow version of Soul Breaker
 721 | EF_ADO_STR                     | Adoramus (lightning bolt)
 722 | EF_IGN_STR                     | Ignition Break (big explosion)
 723 | EF_CHIMTO2                     | Hundred Spear (sound effect)
 724 | EF_WINDCUTTER                  | Green version of Detecting
 725 | EF_DETECT2                     | Oratorio (like Detecting)
 726 | EF_FROSTMYSTY                  | Frost Misty (blue vapor and bubbles)
 727 | EF_CRIMSON_STR                 | Crimson Rock
 728 | EF_HELL_STR                    | Small fire (part of Hell Inferno)
 729 | EF_SPR_MASH                    | Marsh of Abyss (like Close Confine)
 730 | EF_SPR_SOULE                   | Small, cartoony explosion (part of Soul Expansion)
 731 | EF_DHOWL_STR                   | Dragon Howling (blinking, expanding circle)
 732 | EF_EARTHWALL                   | Spike from the ground
 733 | EF_SOULBREAKER4                | Fluffy Ball flying by
 734 | EF_CHAINL_STR                  | Chain Lightning
 735 | EF_CHOOKGI_FIRE                | (Nothing)
 736 | EF_CHOOKGI_WIND                | (Nothing)
 737 | EF_CHOOKGI_WATER               | (Nothing)
 738 | EF_CHOOKGI_GROUND              | (Nothing)
 739 | EF_MAGENTA_TRAP                | Old Magenta Trap
 740 | EF_COBALT_TRAP                 | Old Cobald Trap
 741 | EF_MAIZE_TRAP                  | Old Maize Trap
 742 | EF_VERDURE_TRAP                | Old Verdure Trap
 743 | EF_NORMAL_TRAP                 | White Ranger Trap
 744 | EF_CLOAKING2                   | Camouflage
 745 | EF_AIMED_STR                   | Aimed Bolt (crosshairs)
 746 | EF_ARROWSTORM_STR              | Arrow Storm
 747 | EF_LAULAMUS_STR                | Falling white feathers
 748 | EF_LAUAGNUS_STR                | Falling blue feathers
 749 | EF_MILSHIELD_STR               | Millennium Shield
 750 | EF_CONCENTRATION2              | Detonator (blue sparkles)
 751 | EF_FIREBALL2                   | Releasing summoned warlock spheres
 752 | EF_BUNSINJYUTSU2               | Like Energy Coat, but not as dark
 753 | EF_CLEARTIME                   | Clearance
 754 | EF_GLASSWALL3                  | Green warp portal (root of Epiclesis)
 755 | EF_ORATIO                      | Oratio (spinning blue symbol)
 756 | EF_POTION_BERSERK2             | Enchant Blade (like Berserk Potion)
 757 | EF_CIRCLEPOWER                 | Third Class Aura (Middle)
 758 | EF_ROLLING1                    | Rolling Cutter - Spin Count 1
 759 | EF_ROLLING2                    | Rolling Cutter - Spin Count 2
 760 | EF_ROLLING3                    | Rolling Cutter - Spin Count 3
 761 | EF_ROLLING4                    | Rolling Cutter - Spin Count 4
 762 | EF_ROLLING5                    | Rolling Cutter - Spin Count 5
 763 | EF_ROLLING6                    | Rolling Cutter - Spin Count 6
 764 | EF_ROLLING7                    | Rolling Cutter - Spin Count 7
 765 | EF_ROLLING8                    | Rolling Cutter - Spin Count 8
 766 | EF_ROLLING9                    | Rolling Cutter - Spin Count 9
 767 | EF_ROLLING10                   | Rolling Cutter - Spin Count 10
 768 | EF_PURPLEBODY                  | Blinking
 769 | EF_STIN6                       | Cross Ripper Slasher (flying knives)
 770 | EF_RG_COIN4                    | Strip sound
 771 | EF_POISONWAV                   | Poison sound
 772 | EF_POISONSMOKE                 | Poison particles
 773 | EF_GUMGANG4                    | Expanding purple aura (part of Phantom Menace)
 774 | EF_SHIELDBOOMERANG4            | Axe Boomerang
 775 | EF_CASTSPIN2                   | Spinning character sprite
 776 | EF_VULCANWAV                   | Like Desperado sound effect
 777 | EF_AGIUP2                      | Faded light from the ground [S]
 778 | EF_DETECT3                     | Expanding white aura (like Clearance)
 779 | EF_AGIUP3                      | Faded light from the ground [S]
 780 | EF_DETECT4                     | Expanding red aura (from Infrared Scan)
 781 | EF_ELECTRIC3                   | Magnetic Field (purple chains)
 782 | EF_GUARD4                      | All-around shield [S]
 783 | EF_BOTTOM_BARRIER              | Yellow shaft of light
 784 | EF_BOTTOM_STEALTH              | White shaft of light
 785 | EF_REPAIRTIME                  | Upward flying wrenches
 786 | EF_NC_ANAL                     | Symbol with bleeping sound [S]
 787 | EF_FIRETHROW                   | Flare Launcher (line of fire)
 788 | EF_VENOMIMPRESS                | Venom Impress (green skull)
 789 | EF_FROSTMISTY                  | Freezing Status Effect (two ancillas)
 790 | EF_BURNING                     | Burning Status Effect (flame symbol)
 791 | EF_COLDTHROW                   | Two ice shots
 792 | EF_MAKEHALLU                   | Upward streaming white particles
 793 | EF_HALLUTIME                   | Same, but more brief
 794 | EF_INFRAREDSCAN                | Infrared Scan (red lasers)
 795 | EF_CRASHAXE                    | Power Swing (axe crash)
 796 | EF_GTHUNDER                    | Spinning blue triangles
 797 | EF_STONERING                   | Stapo
 798 | EF_INTIMIDATE2                 | Red triangles (like Intimidate)
 799 | EF_STASIS                      | Stasis (expanding blue mist) [S]
 800 | EF_REDLINE                     | Hell Inferno (red lights)
 801 | EF_FROSTDIVER3                 | Jack Frost unit (ice spikes)
 802 | EF_BOTTOM_BASILICA2            | White Imprison
 803 | EF_RECOGNIZED                  | Recognized Spell
 804 | EF_TETRA                       | Tetra Vortex [S]
 805 | EF_TETRACASTING                | Tetra Vortex cast animation (blinking colors)
 806 | EF_FIREBALL3                   | Flying by as fast as a rocket
 807 | EF_INTIMIDATE3                 | Kidnapping sound
 808 | EF_RECOGNIZED2                 | Like Recognized Spell, but one symbol
 809 | EF_CLOAKING3                   | Shadowy filter [S]
 810 | EF_INTIMIDATE4                 | Damp thud sound [S]
 811 | EF_STRETCH                     | Body Painting
 812 | EF_BLACKBODY                   | Black expanding aura
 813 | EF_ENERVATION                  | Masquerade - Enervation
 814 | EF_ENERVATION2                 | Masquerade - Groomy
 815 | EF_ENERVATION3                 | Masquerade - Ignorance
 816 | EF_ENERVATION4                 | Masquerade - Laziness
 817 | EF_ENERVATION5                 | Masquerade - Unlucky
 818 | EF_ENERVATION6                 | Masquerade - Weakness
 819 | EF_LINELINK4                   | (Nothing)
 820 | EF_RG_COIN5                    | Strip Accessory
 821 | EF_WATERFALL_ANI               | Waterfall
 822 | EF_BOTTOM_MANHOLE              | Dimension Door (spinning blue aura)
 823 | EF_MANHOLE                     | in-the-manhole effect
 824 | EF_MAKEFEINT                   | Some filter
 825 | EF_FORESTLIGHT6                | Dimension Door (aura + blue light)
 826 | EF_DARKCASTING2                | Expanding black casting anim.
 827 | EF_BOTTOM_ANI                  | Chaos Panic (spinning brown aura)
 828 | EF_BOTTOM_MAELSTROM            | Maelstrom (spinning pink aura)
 829 | EF_BOTTOM_BLOODYLUST           | Bloody Lust (spinning red aura)
 830 | EF_BEGINSPELL_N1               | Blue aura (Arch Bishop cast animation)
 831 | EF_BEGINSPELL_N2               | Blue cone [S]
 832 | EF_HEAL_N                      | Sonic Wave
 833 | EF_CHOOKGI_N                   | (Nothing)
 834 | EF_JOBLVUP50_2                 | Light shooting away circlish
 835 | EF_CHEMICAL2DASH2              | Fastness yellow-reddish
 836 | EF_CHEMICAL2DASH3              | Fastness yellow-pinkish
 837 | EF_ROLLINGCAST                 | Casting [S]
 838 | EF_WATER_BELOW                 | Watery aura
 839 | EF_WATER_FADE                  | [Client Error]
 840 | EF_BEGINSPELL_N3               | Red cone
 841 | EF_BEGINSPELL_N4               | Green cone
 842 | EF_BEGINSPELL_N5               | Yellow cone
 843 | EF_BEGINSPELL_N6               | White cone
 844 | EF_BEGINSPELL_N7               | Purple cone
 845 | EF_BEGINSPELL_N8               | light-bluish turquoise cone
 846 | EF_WATER_SMOKE                 | (Nothing)
 847 | EF_DANCE1                      | Gloomy Day (white/red light rays)
 848 | EF_DANCE2                      | Gloomy Day (white/blue light rays)
 849 | EF_LINKPARTICLE                | (Nothing)
 850 | EF_SOULLIGHT2                  | (Nothing)
 851 | EF_SPR_PARTICLE                | Green mushy-foggy stuff (dull)
 852 | EF_SPR_PARTICLE2               | Green mushy-foggy stuff (bright)
 853 | EF_SPR_PLANT                   | Bright green flower area
 854 | EF_CHEMICAL_V                  | Blue beam of light with notes
 855 | EF_SHOOTPARTICLE               | (Nothing)
 856 | EF_BOT_REVERB                  | Reverberation (red eighth notes)
 857 | EF_RAIN_PARTICLE               | Severe Rainstorm (falling red and blue beams)
 858 | EF_CHEMICAL_V2                 | Deep Sleep Lullaby (two red beams and music notes)
 859 | EF_SECRA                       | Holograph of text (blue)
 860 | EF_BOT_REVERB2                 | Distorted note (blue)
 861 | EF_CIRCLEPOWER2                | Green aura (from Circle of Life's Melody)
 862 | EF_SECRA2                      | Randomize Spell (holograph of text)
 863 | EF_CHEMICAL_V3                 | Dominion Impulse (two spears of light)
 864 | EF_ENERVATION7                 | Gloomy Day (colorful lines)
 865 | EF_CIRCLEPOWER3                | Blue aura (from Song of Mana)
 866 | EF_SPR_PLANT2                  | Dance with a Warg (Wargs)
 867 | EF_CIRCLEPOWER4                | Yellow aura (from Dance with a Warg)
 868 | EF_SPR_PLANT3                  | Song of Mana (Violies)
 869 | EF_RG_COIN6                    | Strip sound [S]
 870 | EF_SPR_PLANT4                  | Ghostly Succubuses of fire
 871 | EF_CIRCLEPOWER5                | Red aura (from Lerad's Dew)
 872 | EF_SPR_PLANT5                  | Lerad's Dew (Minerals)
 873 | EF_CIRCLEPOWER6                | Stargate-wormhole stuff (bright purple)
 874 | EF_SPR_PLANT6                  | Melody of Sink (Ktullanuxes)
 875 | EF_CIRCLEPOWER7                | Stargate-wormhole stuff (bright turquoise)
 876 | EF_SPR_PLANT7                  | Warcry of Beyond (Garms)
 877 | EF_CIRCLEPOWER8                | Stargate-wormhole stuff (white)
 878 | EF_SPR_PLANT8                  | Unlimited Humming Voice (Miyabi Ningyos)
 879 | EF_HEARTASURA                  | Siren's Voice (heart-like)
 880 | EF_BEGINSPELL_150              | Bluish castish cone
 881 | EF_LEVEL99_150                 | Blue aura
 882 | EF_PRIMECHARGE                 | Whirl of fireflies (red)
 883 | EF_GLASSWALL4                  | Epiclesis (transparent green tree)
 884 | EF_GRADIUS_LASER               | Green beam
 885 | EF_BASH3D6                     | Blue light beams
 886 | EF_GUMGANG5                    | Blue castish cone
 887 | EF_HITLINE8                    | Wavy sparks
 888 | EF_ELECTRIC4                   | Earth Shaker (same as 432)
 889 | EF_TEIHIT1T                    | Fast light beams
 890 | EF_SPINMOVE                    | Rotation
 891 | EF_FIREBALL4                   | Magic shots [S]
 892 | EF_TRIPLEATTACK4               | Fastness with hitting sound[S]
 893 | EF_CHEMICAL3S                  | Blue-white light passing by
 894 | EF_GROUNDSHAKE                 | (Nothing)
 895 | EF_DQ9_CHARGE                  | Big wheel of flat light beams
 896 | EF_DQ9_CHARGE2                 | Still sun shaped lightning aura
 897 | EF_DQ9_CHARGE3                 | Animated sun shaped lightning aura
 898 | EF_DQ9_CHARGE4                 | Animated, curvy sun shaped lightning aura
 899 | EF_BLUELINE                    | White/red light shots from below
 900 | EF_SELFSCROLL                  | Animated, slow curvy sun shaped lightning aura
 901 | EF_SPR_LIGHTPRINT              | Explosion
 902 | EF_PNG_TEST                    | Floating bedtable texture
 903 | EF_BEGINSPELL_YB               | Castish flamey cone
 904 | EF_CHEMICAL2DASH4              | Yellow/pink lights passing by
 905 | EF_GROUNDSHAKE2                | Expanding circle
 906 | EF_PRESSURE2                   | Shield Press (falling shield)
 907 | EF_RG_COIN7                    | Chainy, metalish sound [S]
 908 | EF_PRIMECHARGE2                | Prestige (sphere of yellow particles)
 909 | EF_PRIMECHARGE3                | Banding (sphere of red particles)
 910 | EF_PRIMECHARGE4                | Inspiration (sphere of blue particles)
 911 | EF_GREENCASTING                | Green castish animation [S]
 912 | EF_WALLOFTHORN                 | Wall of Thorns unit (green fog cloud)
 913 | EF_FIREBALL5                   | Magic projectiles
 914 | EF_THROWITEM11                 | (Nothing)
 915 | EF_SPR_PLANT9                  | Crazy Weed
 916 | EF_DEMONICFIRE                 | Demonic Fire
 917 | EF_DEMONICFIRE2                | More angry, demonic flames
 918 | EF_DEMONICFIRE3                | Fire Insignia (demonic flames)
 919 | EF_HELLSPLANT                  | Hell's Plant (green snapping plant)
 920 | EF_FIREWALL2                   | Fire Walk unit
 921 | EF_VACUUM                      | Vacuum Extreme (whirlwind)
 922 | EF_SPR_PLANT10                 | Psychic Wave
 923 | EF_SPR_LIGHTPRINT2             | Poison Buster
 924 | EF_POISONSMOKE2                | Poisoning animation
 925 | EF_MAKEHALLU2                  | Some filter
 926 | EF_SHOCKWAVE2                  | Electric Walk unit
 927 | EF_SPR_PLANT11                 | Earth Grave (speary roots)
 928 | EF_COLDTHROW2                  | Ice cloud projectiles
 929 | EF_DEMONICFIRE4                | Warmer (field of flames)
 930 | EF_PRESSURE3                   | Varetyr Spear (falling spear)
 931 | EF_LINKPARTICLE2               | (Nothing)
 932 | EF_SOULLIGHT3                  | Firefly
 933 | EF_CHAREFFECT                  | [Client Crash]
 934 | EF_GUMGANG6                    | White, castishly expanding cone
 935 | EF_FIREBALL6                   | Green magic projectile
 936 | EF_GUMGANG7                    | Red, castishly expanding cone
 937 | EF_GUMGANG8                    | Yellow, castishly expanding cone
 938 | EF_GUMGANG9                    | Dark-red, castishly expanding cone
 939 | EF_BOTTOM_DE2                  | Blue, conish aura
 940 | EF_COLDSTATUS                  | Snow flake
 941 | EF_SPR_LIGHTPRINT3             | Explosion of red, demonic fire
 942 | EF_WATERBALL3                  | Expanding, white dome
 943 | EF_HEAL_N2                     | Green, fluffy projectile
 944 | EF_RAIN_PARTICLE2              | Falling gems
 945 | EF_CLOUD9                      | (Nothing)
 946 | EF_YELLOWFLY3                  | Floating lights
 947 | EF_EL_GUST                     | Blue lightning sphere
 948 | EF_EL_BLAST                    | Two blue lightning spheres
 949 | EF_EL_AQUAPLAY                 | Flat, spinning diamond
 950 | EF_EL_UPHEAVAL                 | Circling, planetlike spheres
 951 | EF_EL_WILD_STORM               | Three lightning spheres
 952 | EF_EL_CHILLY_AIR               | Flat, spinning gem and two lightning spheres
 953 | EF_EL_CURSED_SOIL              | Spinning, planetlike spheres
 954 | EF_EL_COOLER                   | Two lightblue glowing spheres
 955 | EF_EL_TROPIC                   | Three spinning flame spheres
 956 | EF_EL_PYROTECHNIC              | Flame
 957 | EF_EL_PETROLOGY                | Spinning planetlike sphere
 958 | EF_EL_HEATER                   | Two flames
 959 | EF_POISON_MIST                 | Purple flame
 960 | EF_ERASER_CUTTER               | Small yellow explosion
 961 | EF_SILENT_BREEZE               | Cartoony whirlwind
 962 | EF_MAGMA_FLOW                  | Rising fire
 963 | EF_GRAYBODY                    | Dark filter (like Stone Curse)
 964 | EF_LAVA_SLIDE                  | Same as 920
 965 | EF_SONIC_CLAW                  | Small white explosion
 966 | EF_TINDER_BREAKER              | Bone crack
 967 | EF_MIDNIGHT_FRENZY             | Another little explosion
 968 | EF_MACRO                       |
 969 | EF_CHEMICAL_ALLRANGE           |
 970 | EF_TETRA_FIRE                  |
 971 | EF_TETRA_WATER                 |
 972 | EF_TETRA_WIND                  |
 973 | EF_TETRA_GROUND                |
 974 | EF_EMITTER                     |
 975 | EF_VOLCANIC_ASH                |
 976 | EF_LEVEL99_ORB1                |
 977 | EF_LEVEL99_ORB2                |
 978 | EF_LEVEL150                    |
 979 | EF_LEVEL150_SUB                |
 980 | EF_THROWITEM4_1                |
 981 | EF_THROW_HAPPOKUNAI            |
 982 | EF_THROW_MULTIPLE_COIN         |
 983 | EF_THROW_BAKURETSU             |
 984 | EF_ROTATE_HUUMARANKA           |
 985 | EF_ROTATE_BG                   |
 986 | EF_ROTATE_LINE_GRAY            |
 987 | EF_2011RWC                     |
 988 | EF_2011RWC2                    |
 989 | EF_KAIHOU                      |
 990 | EF_GROUND_EXPLOSION            |
 991 | EF_KG_KAGEHUMI                 |
 992 | EF_KO_ZENKAI_WATER             |
 993 | EF_KO_ZENKAI_LAND              |
 994 | EF_KO_ZENKAI_FIRE              |
 995 | EF_KO_ZENKAI_WIND              |
 996 | EF_KO_JYUMONJIKIRI             |
 997 | EF_KO_SETSUDAN                 |
 998 | EF_RED_CROSS                   |
 999 | EF_KO_IZAYOI                   |
1000 | EF_ROTATE_LINE_BLUE            |
1001 | EF_KG_KYOMU                    |
1002 | EF_KO_HUUMARANKA               |
1003 | EF_BLUELIGHTBODY               |
1004 | EF_KAGEMUSYA                   |
1005 | EF_OB_GENSOU                   |
1006 | EF_NO100_FIRECRACKER           |
1007 | EF_KO_MAKIBISHI                |
1008 | EF_KAIHOU1                     |
1009 | EF_AKAITSUKI                   |
1010 | EF_ZANGETSU                    |
1011 | EF_GENSOU                      |
1012 | EF_HAT_EFFECT                  |
1013 | EF_CHERRYBLOSSOM               |
1014 | EF_EVENT_CLOUD                 |
1015 | EF_RUN_MAKE_OK                 |
1016 | EF_RUN_MAKE_FAILURE            |
1017 | EF_MIRESULT_MAKE_OK            |
1018 | EF_MIRESULT_MAKE_FAIL          |
1019 | EF_ALL_RAY_OF_PROTECTION       |
1020 | EF_VENOMFOG                    |
1021 | EF_DUSTSTORM                   |
1022 | EF_LEVEL160                    |
1023 | EF_LEVEL160_SUB                |
1024 | EF_MAPCHAIN                    |
1025 | EF_MAGIC_FLOOR                 |
1026 | EF_ICEMINE                     |
1027 | EF_FLAMECORSS                  |
1028 | EF_ICEMINE_1                   |
1029 | EF_DANCE_BLADE_ATK             |
1030 | EF_DARKPIERCING                |
1031 | EF_INVINCIBLEOFF2              |
1032 | EF_MAXPAIN                     |
1033 | EF_DEATHSUMMON                 |
1034 | EF_MOONSTAR                    |
1035 | EF_STRANGELIGHTS               |
1036 | EF_SUPER_STAR                  |
1037 | EF_YELLOBODY                   |
1038 | EF_COLORPAPER2                 |
1039 | EF_EVILS_PAW                   |
1040 | EF_GC_DARKCROW                 |
1041 | EF_RK_DRAGONBREATH_WATER       |
1042 | EF_ALL_FULL_THROTTLE           |
1043 | EF_SR_FLASHCOMBO               |
1044 | EF_RK_LUXANIMA                 |
1045 | EF_CLOUD10                     |
1046 | EF_SO_ELEMENTAL_SHIELD         |
1047 | EF_AB_OFFERTORIUM              |
1048 | EF_WL_TELEKINESIS_INTENSE      |
1049 | EF_GN_ILLUSIONDOPING           |
1050 | EF_NC_MAGMA_ERUPTION           |
1051 | EF_LG_KINGS_GRACE              |
1052 | EF_BLOODDRAIN2                 |
1053 | EF_NPC_WIDEWEB                 |
1054 | EF_NPC_BURNT                   |
1055 | EF_NPC_CHILL                   |
1056 | EF_RA_UNLIMIT                  |
1057 | EF_AB_OFFERTORIUM_RING         |
1058 | EF_SC_ESCAPE                   |
1059 | EF_WM_FRIGG_SONG               |
1060 | EF_FLICKER                     |
1061 | EF_C_MAKER                     |
1062 | EF_HAMMER_OF_GOD               |
1063 | EF_MASS_SPIRAL                 |
1064 | EF_FIRE_RAIN                   |
1065 | EF_WHITEBODY                   |
1066 | EF_BANISHING_BUSTER            |
1067 | EF_SLUGSHOT                    |
1068 | EF_D_TAIL                      |
1069 | EF_BIND_TRAP1                  |
1070 | EF_BIND_TRAP2                  |
1071 | EF_BIND_TRAP3                  |
1072 | EF_JUMPBODY1                   |
1073 | EF_ANIMATED_EMITTER            |
1074 | EF_RL_EXPLOSION                |
1075 | EF_C_MAKER_1                   |
1076 | EF_QD_SHOT                     |
1077 | EF_P_ALTER                     |
1078 | EF_S_STORM                     |
1079 | EF_MUSIC_HAT                   |
1080 | EF_CLOUD_KILL                  |
1081 | EF_ESCAPE                      |
1082 | EF_XENO_SLASHER                |
1083 | EF_FLOWERSMOKE                 |
1084 | EF_FSTONE                      |
1085 | EF_QSCARABA                    |
1086 | EF_LJOSALFAR                   |
1087 | EF_HAPPINESSSTAR               |
1088 | EF_POWER_OF_GAIA               |
1089 | EF_MAPLE_FALLS                 |
1090 | EF_MARKING_USE_CHANGEMONSTER   |
1091 | EF_MAGICAL_FEATHER             |
1092 | EF_MERMAID_LONGING             |
1093 | EF_GIFT_OF_SNOW                |
1094 | EF_ACH_COMPLETE                |
1095 | EF_TIME_ACCESSORY              |
1096 | EF_SPRITEMABLE                 |
1097 | EF_TUNAPARTY                   |
1098 | EF_FRESHSHRIMP                 |
1098 | EF_FRESHSHRIMP |
1099 | EF_UNK_1099 |
1100 | EF_UNK_1100 |
1101 | EF_SU_SV_STEMSPEAR |
1102 | EF_SU_TUNABELLY |
1103 | EF_SU_SCRATCH |
1104 | EF_SU_CN_POWDERING |
1105 | EF_SU_BITE |
1106 | EF_UNK_1106 |
1107 | EF_SU_SCAROFTAROU |
1108 | EF_SU_ARCLOUSEDASH |
1109 | EF_SU_PICKYPECK |
1110 | EF_SU_SV_ROOTTWIST |
1111 | EF_UNK_1111 |
1112 | EF_UNK_1112 |
1113 | EF_UNK_1113 |
1114 | EF_WARNING_PLANE |
1115 | EF_SU_CN_METEOR |
1116 | EF_SU_BUNCHOFSHRIMP |
1117 | EF_UNK_1117 |
1118 | EF_UNK_1118 |
1119 | EF_BITE_SCAR |
1120 | EF_SU_LUNATIC_CARROT_BEAT |
1121 | EF_WIDE_CRITICAL_WOUND |
1122 | EF_SU_SOUL_ATTACK |
1123 | EF_SU_GROOMING |
1124 | EF_SU_CHATTERING |
1125 | EF_SU_LOPE |
1126 | EF_SU_HISS |
1127 | EF_SU_POWEROFFLOCK |
1128 | EF_UNK_1128 |
1129 | EF_SU_SVG_SPIRIT |
1130 | EF_BAKURETSU_HADOU |
1131 | EF_SU_SPIRIT_OF_LIFE |
1132 | EF_SU_STOOP |
1133 | EF_FIREDANCE |
1134 | EF_RICHS_COIN_A |
1135 | EF_RL_B_TRAP |
1136 | EF_RL_ANTI_MATERIAL_BLAST |
1137 | EF_E_CHAIN |
1138 | EF_HEAT_BARREL |
1139 | EF_H_MINE |
1140 | EF_FALLEN_ANGEL |
1141 | EF_WE_ONEFOREVER |
1142 | EF_WE_CHEERUP |
1143 | EF_UNK_1143 |
1144 | EF_UNK_1144 |
1145 | EF_RL_HAMMER_OF_GOD |
1146 | EF_UNK_1146 |
1147 | EF_POPCORN |
1148 | EF_RL_R_TRIP |
1149 | EF_IMMUNE_PROPERTY |
1150 | EF_MOVE_COORDINATE |
1151 | EF_IMMUNE_PROPERTY_NOTHING |
1152 | EF_IMMUNE_PROPERTY_WATER |
1153 | EF_IMMUNE_PROPERTY_GROUND |
1154 | EF_IMMUNE_PROPERTY_FIRE |
1155 | EF_IMMUNE_PROPERTY_WIND |
1156 | EF_IMMUNE_PROPERTY_POISON |
1157 | EF_IMMUNE_PROPERTY_SAINT |
1158 | EF_IMMUNE_PROPERTY_DARKNESS |
1159 | EF_IMMUNE_PROPERTY_TELEKINESIS |
1160 | EF_IMMUNE_PROPERTY_UNDEAD |
1161 | EF_QUAGMIRE_VISUAL |
1162 | EF_LORD_OF_VERMILLION_VISUAL |
1163 | EF_METEOR_STORM_VISUAL |
1164 | EF_UNK_1164 |
1165 | EF_UNK_1165 |
1166 | EF_UNK_1166 |
1167 | EF_UNK_1167 |
1168 | EF_UNK_1168 |
1169 | EF_UNK_1169 |
1170 | EF_UNK_1170 |
1171 | EF_UNK_1171 |
1172 | EF_UNK_1172 |
1173 | EF_UNK_1173 |
1174 | EF_UNK_1174 |
1175 | EF_UNK_1175 |
1176 | EF_UNK_1176 |
1177 | EF_UNK_1177 |
1178 | EF_UNK_1178 |
1179 | EF_UNK_1179 |
1180 | EF_UNK_1180 |
1181 | EF_UNK_1181 |
1182 | EF_UNK_1182 |
1183 | EF_UNK_1183 |
1184 | EF_UNK_1184 |
1185 | EF_WARPZONE3 |
1186 | EF_DROPITEM_PINK |
1187 | EF_UNK_1187 |
1188 | EF_UNK_1188 |
1189 | EF_DROPITEM_YELLOW |
1190 | EF_DROPITEM_PURPLE |
1191 | EF_UNK_1191 |
1192 | EF_RANDOM_OPT_YELLOW |
1193 | EF_UNK_1193 |
1194 | EF_UNK_1194 |
1195 | EF_AUTOSHADOWSPELL_ACTIVE |
1196 | EF_NEW_CLOUD_KILL |
1197 | EF_LIGHTSPHERE_SUN |
1198 | EF_LIGHTSPHERE_MOON |
1199 | EF_LIGHTSPHERE_STAR |
1200 | EF_THUNDER_PLAZMA_BLAST |
1201 | EF_UNK_1201 |
1202 | EF_NOVAEXPLOSING |
1203 | EF_STAR_EMPEROR |
1204 | EF_SMA_BLACK |
1205 | EF_SMA_BLACK2 |
1206 | EF_STIN_BLACK |
1207 | EF_PEONG_BLACK |
1208 | EF_ENERGYDRAIN_BLACK |
1209 | EF_BLINK_BODY |
1210 | EF_LINELINK5 |
1211 | EF_SUBJECT_AURA_1211 |
1212 | EF_SUBJECT_AURA_1212 |
1213 | EF_SUBJECT_AURA_1213 |
1214 | EF_SUN_STANCE |
1215 | EF_LUNAR_STANCE |
1216 | EF_STAR_STANCE |
1217 | EF_UNIVERSE_STANCE |
1218 | EF_SOLARBURST |
1219 | EF_SJ_DOCUMENT |
1220 | EF_FALLING_STAR |
1221 | EF_FLASH_KICK |
1222 | EF_SOUL_UNITY |
1223 | EF_STORMKICK8 |
1224 | EF_SOLAR_EXPLOSION |
1225 | EF_SOUL_COLLECT |
1226 | EF_LEVEL185 |
1227 | EF_LEVEL185_SUB |
1228 | EF_SOUL_GOLEM |
1229 | EF_NEWMOON_KICK |
1230 | EF_FULLMOON_KICK |
1231 | EF_BOOK_OF_DIMENSION |
1232 | EF_BOOK_OF_CREATINGSTAR |
1233 | EF_CURSE_EXPLOSION |
1234 | EF_SOUL_REAPER |
1235 | EF_SOUL_SHADOW |
1236 | EF_SOUL_FAIRY |
1237 | EF_SOUL_FALCON |
1238 | EF_SOUL_CURSE |
1239 | EF_PROMINENCE_KICK |
1240 | EF_SOUL_REAPER_COLLECT |
1241 | EF_UNK_1241 |
1242 | EF_SOUL_EXPLOSION |
1243 | EF_SOUL_REVOLVE |
1244 | EF_TEST_EFFECT_00 |
1245 | EF_TEST_EFFECT_01 |
1246 | EF_TEST_EFFECT_02 |
1247 | EF_TEST_EFFECT_03 |
1248 | EF_TEST_EFFECT_04 |
1249 | EF_TEST_EFFECT_05 |
1250 | EF_TEST_EFFECT_06 |
1251 | EF_TEST_EFFECT_07 |
1252 | EF_TEST_EFFECT_08 |
1253 | EF_TEST_EFFECT_09 |
1254 | EF_NEW_METEORSTORM |
1255 | EF_NEW_METEORSTORM_BOTTOM |
1256 | EF_UNK_1256 |
1257 | EF_UNK_1257 |
1258 | EF_NEW_ADORAMUS |
1259 | EF_NEW_ADORAMUS_BOTTOM |
1260 | EF_TETRA_VORTEX_CAST |
1261 | EF_TETRA_VORTEX_CORE |
1262 | EF_TETRA_VORTEX_BALL_1 |
1263 | EF_TETRA_VORTEX_BALL_2 |
1264 | EF_TETRA_VORTEX_BALL_3 |
1265 | EF_TETRA_VORTEX_BALL_4 |
1266 | EF_TETRA_VORTEX_FIRE_EXP |
1267 | EF_TETRA_VORTEX_WATER_EXP |
1268 | EF_TETRA_VORTEX_WIND_EXP |
1269 | EF_TETRA_VORTEX_EARTH_EXP |
1270 | EF_TETRA_VORTEX_FIRE_GROUND |
1271 | EF_TETRA_VORTEX_WATER_GROUND |
1272 | EF_TETRA_VORTEX_WIND_GROUND |
1273 | EF_TETRA_VORTEX_EARTH_GROUND |
1274 | EF_NEW_CRIMSONROCK |
1275 | EF_NEW_CRIMSONROCK_BOTTOM |
1276 | EF_NEW_SEVERERAINSTORM |
1277 | EF_TETRA_VORTEX_CORE_GROUND |
1278 | EF_TETRA_VORTEX_FIRE_SUB |
1279 | EF_TETRA_VORTEX_WATER_SUB |
1280 | EF_TETRA_VORTEX_WIND_SUB |
1281 | EF_TETRA_VORTEX_EARTH_SUB |
1282 | EF_NEW_DIAMONDDUST |
1283 | EF_NEW_DIAMONDDUST_BOTTOM |
1284 | EF_NEW_DIAMONDDUST_CAST |
1285 | EF_NEW_SEVERERAINSTORM_CAST |
1286 | EF_NEW_SEVERERAINSTORM_HIT |
1287 | EF_NEW_SECRAMENT |
1288 | EF_NEW_PSYCHICWAVE |
1289 | EF_NEW_PSYCHICWAVE_BOTTOM |
1290 | EF_NEW_PSYCHICWAVE_CAST |
1291 | EF_UNK_1291 |
1292 | EF_UNK_1292 |
1293 | EF_NEW_ARROWSTORM_00 |
1294 | EF_NEW_ARROWSTORM_01 |
1295 | EF_NEW_SECRAMENT_AURA |
1296 | EF_NEW_TRIANGLESHOT |
1297 | EF_NEW_TRIANGLESHOT_BOTTOM |
1298 | EF_NEW_CRIMSONROCK_SUB |
1299 | EF_NEW_ROLLINGCUTTER |
1300 | EF_NEW_ROLLINGCUTTER_COUNT_01 |
1301 | EF_NEW_ROLLINGCUTTER_COUNT_02 |
1302 | EF_NEW_ROLLINGCUTTER_COUNT_03 |
1303 | EF_NEW_ROLLINGCUTTER_COUNT_04 |
1304 | EF_NEW_ROLLINGCUTTER_COUNT_05 |
1305 | EF_NEW_ROLLINGCUTTER_COUNT_06 |
1306 | EF_NEW_ROLLINGCUTTER_COUNT_07 |
1307 | EF_NEW_ROLLINGCUTTER_COUNT_08 |
1308 | EF_NEW_ROLLINGCUTTER_COUNT_09 |
1309 | EF_NEW_ROLLINGCUTTER_COUNT_10 |
1310 | EF_NEW_RAMPAGEBLASTER |
1311 | EF_NEW_RAMPAGEBLASTER_BOTTOM |
1312 | EF_NEW_FEINTBOMB |
1313 | EF_NEW_FEINTBOMB_BOTTOM |
1314 | EF_NEW_CROSSRIPPERSLASHER |
1315 | EF_NEW_CROSSRIPPERSLASHER_00 |
1316 | EF_NEW_CROSSRIPPERSLASHER_01 |
1317 | EF_NEW_CROSSRIPPERSLASHER_03 |
1318 | EF_NEW_CROSSRIPPERSLASHER_05 |
1319 | EF_NEW_CROSSRIPPERSLASHER_06 |
1320 | EF_NEW_CROSSRIPPERSLASHER_07 |
1321 | EF_NEW_CROSSRIPPERSLASHER_09 |
1322 | EF_NEW_CROSSRIPPERSLASHER_11 |
1323 | EF_NEW_TIGERCANNON |
1324 | EF_NEW_TRIANGLESHOT_ARROW |
1325 | EF_UNK_1325 |
1326 | EF_UNK_1326 |
1327 | EF_UNK_1327 |
1328 | EF_UNK_1328 |
1329 | EF_UNK_1329 |
1330 | EF_UNK_1330 |
1331 | EF_UNK_1331 |
1332 | EF_UNK_1332 |
1333 | EF_UNK_1333 |
1334 | EF_UNK_1334 |
1335 | EF_UNK_1335 |
1336 | EF_UNK_1336 |
1337 | EF_UNK_1337 |
1338 | EF_UNK_1338 |
1339 | EF_UNK_1339 |
1340 | EF_UNK_1340 |
1341 | EF_UNK_1341 |
1342 | EF_UNK_1342 |
1343 | EF_UNK_1343 |
1344 | EF_UNK_1344 |
1345 | EF_UNK_1345 |
1346 | EF_UNK_1346 |
1347 | EF_NEW_ARMSCANNON_01_UP |
1348 | EF_NEW_ARMSCANNON_01_DOWN |
1349 | EF_NEW_ARMSCANNON_05_UP |
1350 | EF_NEW_ARMSCANNON_05_DOWN |
1351 | EF_NEW_ARMSCANNON_07_UP |
1352 | EF_NEW_ARMSCANNON_07_DOWN |
1353 | EF_NEW_ARMSCANNON_11_UP |
1354 | EF_NEW_ARMSCANNON_11_DOWN |
1355 | EF_NEW_ARMSCANNON_EXPLOSION |
1356 | EF_NEW_ARMSCANNON_EXPLOSION_BOTTOM |
1357 | EF_NEW_CART_CANNON |
1358 | EF_NEW_CART_CANNON_EXPLOSION |
1359 | EF_NEW_CART_CANNON_EXPLOSION_BOTTOM |
1360 | EF_NEW_CART_CANNON_FIRE |
1361 | EF_NEW_CART_CANNON_FIRE_BOTTOM |
1362 | EF_QSCARABA_VISUAL |
1363 | EF_NEW_AXETORNADO |
1364 | EF_NEW_AXETORNADO_BOTTOM |
1365 | EF_NEW_CART_TORNADO |
1366 | EF_NEW_CART_TORNADO_BOTTOM |
1367 | EF_HELP_ANGEL |
1368 | EF_HELP_ANGEL_BOTTOM |
1369 | EF_NEW_BANISHINGPOINT_TARGET |
1370 | EF_NEW_BANISHINGPOINT_TARGET_BOTTOM |
1371 | EF_NEW_BANISHINGPOINT_CAST |
1372 | EF_NEW_BANISHINGPOINT_CAST_BOTTOM |
1373 | EF_NEW_BANISHINGPOINT_01 |
1374 | EF_NEW_BANISHINGPOINT_05 |
1375 | EF_NEW_BANISHINGPOINT_07 |
1376 | EF_NEW_BANISHINGPOINT_11 |
1377 | EF_VALKYRIE_WING |
1378 | EF_NEW_DRAGONBREATH_BOMB |
1379 | EF_NEW_DRAGONBREATH_BOMB_BOTTOM |
1380 | EF_NEW_DRAGONBREATH_01 |
1381 | EF_NEW_DRAGONBREATH_05 |
1382 | EF_NEW_DRAGONBREATH_07 |
1383 | EF_NEW_DRAGONBREATH_11 |
1384 | EF_NEW_ARMSCANNON_CAST |
1385 | EF_NEW_ARMSCANNON_CAST_BOTTOM |
1386 | EF_NEW_DRAGONBREATH_WATER_BOMB |
1387 | EF_NEW_DRAGONBREATH_WATER_BOMB_BOTTOM |
1388 | EF_NEW_DRAGONBREATH_WATER_01 |
1389 | EF_NEW_DRAGONBREATH_WATER_05 |
1390 | EF_NEW_DRAGONBREATH_WATER_07 |
1391 | EF_NEW_DRAGONBREATH_WATER_11 |
1392 | EF_NEW_COUNTER_SLASH |
1393 | EF_NEW_COUNTER_SLASH_BOTTOM |
1394 | EF_NEW_FATAL_MENACE |
1395 | EF_NEW_FATAL_MENACE_BOTTOM |
1396 | EF_NEW_FATAL_MENACE_CAST |
1397 | EF_NEW_FATAL_MENACE_CAST_BOTTOM |
1398 | EF_UNK_1398 |
1399 | EF_NEW_HEAVENS_DRIVE |
1400 | EF_NEW_CANNON_SPEAR_12 |
1401 | EF_NEW_CANNON_SPEAR_01 |
1402 | EF_NEW_CANNON_SPEAR_03 |
1403 | EF_NEW_CANNON_SPEAR_05 |
1404 | EF_NEW_CANNON_SPEAR_06 |
1405 | EF_NEW_CANNON_SPEAR_07 |
1406 | EF_NEW_CANNON_SPEAR_09 |
1407 | EF_NEW_CANNON_SPEAR_11 |
1408 | EF_NEW_CANNON_SPEAR_BOTTOM |
1409 | EF_NEW_TRIPLEATTACK |
1410 | EF_NEW_BASICATTACK |
1411 | EF_NEW_CRITICALATTACK |
1412 | EF_NEW_RANGEDATTACK |
1413 | EF_NEW_COMET |
1414 | EF_NEW_COMET_BOTTOM |
1415 | EF_NEW_COMET_CAST_BOTTOM |
1416 | EF_NEW_COMET_SUB_EXP |
1417 | EF_NEW_COMET_SUB_EXP_BOTTOM |
1418 | EF_NEW_MOON_SLASH |
1419 | EF_C_AMDARAIS_EFFECT |
1420 | EF_NEW_GRANDCROSS |
1421 | EF_NEW_COMET_CAST |
1422 | EF_NEW_CART_CANNON_CAST |
1423 | EF_NEW_CART_CANNON_CAST_BOTTOM |
1424 | EF_NEW_RAYOFGENESIS |
1425 | EF_NEW_RAYOFGENESIS_CAST |
1426 | EF_NEW_RAYOFGENESIS_CAST_BOTTOM |
1427 | EF_NEW_RAYOFGENESIS_HIT |
1428 | EF_MINEFFECT_ADORAMUS |
1429 | EF_MINEFFECT_ADORAMUS_BOTTOM |
1430 | EF_MINEFFECT_TETRA_CAST |
1431 | EF_MINEFFECT_TETRA_CORE |
1432 | EF_MINEFFECT_TETRA_FIRE |
1433 | EF_MINEFFECT_TETRA_WATER |
1434 | EF_MINEFFECT_TETRA_WIND |
1435 | EF_MINEFFECT_TETRA_EARTH |
1436 | EF_MINEFFECT_TETRA_FIRE_BOTTOM |
1437 | EF_MINEFFECT_TETRA_WATER_BOTTOM |
1438 | EF_MINEFFECT_TETRA_WIND_BOTTOM |
1439 | EF_MINEFFECT_TETRA_EARTH_BOTTOM |
1440 | EF_MINEFFECT_TETRA_CORE_BOTTOM |
1441 | EF_MINEFFECT_CRIMSONROCK |
1442 | EF_MINEFFECT_CRIMSONROCK_BOTTOM |
1443 | EF_NEW_JACKFROST_00 |
1444 | EF_NEW_JACKFROST_01 |
1445 | EF_NEW_JACKFROST_02 |
1446 | EF_NEW_JACKFROST_CAST |
1447 | EF_NEW_JACKFROST_RUNE |
1448 | EF_NEW_JACKFROST_ART |
1449 | EF_NEW_FROSTMISTY |
1450 | EF_MINEFFECT_DIAMONDDUST |
1451 | EF_MINEFFECT_DIAMONDDUST_BOTTOM |
1452 | EF_MINEFFECT_DIAMONDDUST_CAST |
1453 | EF_MINEFFECT_SECRAMENT |
1454 | EF_MINEFFECT_PSYCHICWAVE |
1455 | EF_MINEFFECT_PSYCHICWAVE_BOTTOM |
1456 | EF_MINEFFECT_PSYCHICWAVE_CAST |
1457 | EF_MINEFFECT_ARROWSTORM_00 |
1458 | EF_MINEFFECT_ARROWSTORM_01 |
1459 | EF_MINEFFECT_TRIANGLESHOT |
1460 | EF_MINEFFECT_TRIANGLESHOT_BOTTOM |
1461 | EF_MINEFFECT_RAMPAGEBLASTER |
1462 | EF_MINEFFECT_RAMPAGEBLASTER_BOTTOM |
1463 | EF_MINEFFECT_FEINTBOMB |
1464 | EF_MINEFFECT_FEINTBOMB_BOTTOM |
1465 | EF_NEW_EARTHGRAVE_VISUAL |
1466 | EF_MINEFFECT_ROLLINGCUTTER_CAST |
1467 | EF_MINEFFECT_ROLLINGCUTTER_01 |
1468 | EF_MINEFFECT_ROLLINGCUTTER_02 |
1469 | EF_MINEFFECT_ROLLINGCUTTER_03 |
1470 | EF_MINEFFECT_ROLLINGCUTTER_04 |
1471 | EF_MINEFFECT_ROLLINGCUTTER_05 |
1472 | EF_MINEFFECT_ROLLINGCUTTER_06 |
1473 | EF_MINEFFECT_ROLLINGCUTTER_07 |
1474 | EF_MINEFFECT_ROLLINGCUTTER_08 |
1475 | EF_MINEFFECT_ROLLINGCUTTER_09 |
1476 | EF_MINEFFECT_ROLLINGCUTTER_10 |
1477 | EF_MINEFFECT_CROSSRIPPERSLASHER |
1478 | EF_MINEFFECT_CROSSRIPPERSLASHER_12 |
1479 | EF_MINEFFECT_CROSSRIPPERSLASHER_01 |
1480 | EF_MINEFFECT_CROSSRIPPERSLASHER_03 |
1481 | EF_MINEFFECT_CROSSRIPPERSLASHER_05 |
1482 | EF_MINEFFECT_CROSSRIPPERSLASHER_06 |
1483 | EF_MINEFFECT_CROSSRIPPERSLASHER_07 |
1484 | EF_MINEFFECT_CROSSRIPPERSLASHER_09 |
1485 | EF_MINEFFECT_CROSSRIPPERSLASHER_11 |
1486 | EF_MINEFFECT_ARMSCANNON_01 |
1487 | EF_MINEFFECT_ARMSCANNON_05 |
1488 | EF_MINEFFECT_ARMSCANNON_07 |
1489 | EF_MINEFFECT_ARMSCANNON_11 |
1490 | EF_MINEFFECT_ARMSCANNON_EXPLOSION |
1491 | EF_MINEFFECT_ARMSCANNON_EXPLOSION_BOTTOM |
1492 | EF_MINEFFECT_ARMSCANNON_CAST |
1493 | EF_MINEFFECT_ARMSCANNON_CAST_BOTTOM |
1494 | EF_MINEFFECT_AXETORNADO |
1495 | EF_MINEFFECT_AXETORNADO_BOTTOM |
1496 | EF_MINEFFECT_CART_CANNON_EXPLOSION |
1497 | EF_MINEFFECT_CART_CANNON_EXPLOSION_BOTTOM |
1498 | EF_MINEFFECT_CART_CANNON_FIRE_BOTTOM |
1499 | EF_MINEFFECT_CART_CANNON_CAST |
1500 | EF_MINEFFECT_CART_CANNON_CAST_BOTTOM |
1501 | EF_MINEFFECT_CART_TORNADO |
1502 | EF_MINEFFECT_CART_TORNADO_BOTTOM |
1503 | EF_MINEFFECT_BANISHINGPOINT_TARGET |
1504 | EF_MINEFFECT_BANISHINGPOINT_TARGET_BOTTOM |
1505 | EF_MINEFFECT_BANISHINGPOINT_CAST |
1506 | EF_MINEFFECT_BANISHINGPOINT_CAST_BOTTOM |
1507 | EF_MINEFFECT_BANISHINGPOINT_01 |
1508 | EF_MINEFFECT_BANISHINGPOINT_05 |
1509 | EF_MINEFFECT_BANISHINGPOINT_07 |
1510 | EF_MINEFFECT_BANISHINGPOINT_11 |
1511 | EF_MINEFFECT_CANNON_SPEAR_12 |
1512 | EF_MINEFFECT_CANNON_SPEAR_01 |
1513 | EF_MINEFFECT_CANNON_SPEAR_03 |
1514 | EF_MINEFFECT_CANNON_SPEAR_05 |
1515 | EF_MINEFFECT_CANNON_SPEAR_06 |
1516 | EF_MINEFFECT_CANNON_SPEAR_07 |
1517 | EF_MINEFFECT_CANNON_SPEAR_09 |
1518 | EF_MINEFFECT_CANNON_SPEAR_11 |
1519 | EF_MINEFFECT_CANNON_SPEAR_BOTTOM |
1520 | EF_MINEFFECT_DRAGONBREATH_BOMB |
1521 | EF_MINEFFECT_DRAGONBREATH_01 |
1522 | EF_MINEFFECT_DRAGONBREATH_05 |
1523 | EF_MINEFFECT_DRAGONBREATH_07 |
1524 | EF_MINEFFECT_DRAGONBREATH_11 |
1525 | EF_WHITEIMPRISON_STATE |
1526 | EF_MINEFFECT_DRAGONBREATH_WATER_BOMB |
1527 | EF_MINEFFECT_DRAGONBREATH_WATER_01 |
1528 | EF_MINEFFECT_DRAGONBREATH_WATER_05 |
1529 | EF_MINEFFECT_DRAGONBREATH_WATER_07 |
1530 | EF_MINEFFECT_DRAGONBREATH_WATER_11 |
1531 | EF_POK_THUNDER |
1532 | EF_MINEFFECT_TIGERCANNON |
1533 | EF_MINEFFECT_SEVERERAINSTORM_CAST |
1534 | EF_MINEFFECT_COMET |
1535 | EF_MINEFFECT_COMET_BOTTOM |
1536 | EF_MINEFFECT_COMET_CAST_BOTTOM |
1537 | EF_MINEFFECT_COMET_SUB_EXP |
1538 | EF_MINEFFECT_COMET_SUB_EXP_BOTTOM |
1539 | EF_MINEFFECT_COMET_CAST |
1540 | EF_MINEFFECT_JACKFROST_00 |
1541 | EF_MINEFFECT_JACKFROST_01 |
1542 | EF_MINEFFECT_JACKFROST_02 |
1543 | EF_MINEFFECT_JACKFROST_CAST |
1544 | EF_MINEFFECT_JACKFROST_RUNE |
1545 | EF_NEW_MAGNUM_BREAK |
1546 | EF_NEW_POISONSMOKE_1 |
1547 | EF_NEW_POISONSMOKE_2 |
1548 | EF_NEW_POISONSMOKE_CAST |
1549 | EF_NEW_FEARBREEZE |
1550 | EF_NEW_HELLINFERNO |
1551 | EF_NEW_HELLINFERNO_BOTTOM |
1552 | EF_NEW_HELLINFERNO_CAST_BOTTOM |
1553 | EF_NEW_HELLINFERNO_SUB |
1554 | EF_NEW_HELLINFERNO_SUB_BOTTOM |
1555 | EF_EVILLAND |
1556 | EF_NEW_HEAL_BLUE |
1557 | EF_NEW_CLEARANCE |
1558 | EF_NEW_CLEARANCE_BOTTOM |
1559 | EF_NEW_CLEARANCE_CAST |
1560 | EF_NEW_HEAL_WHITE |
1561 | EF_NEW_VARETYRSPEAR |
1562 | EF_NEW_VARETYRSPEAR_BOTTOM |
1563 | EF_NEW_VARETYRSPEAR_CAST |
1564 | EF_NEW_VARETYRSPEAR_CAST_BOTTOM |
1565 | EF_NEW_HEAL_YELLOW |
1566 | EF_NEW_CROSSIMPACT |
1567 | EF_NEW_CROSSIMPACT_TARGET |
1568 | EF_NEW_CROSSIMPACT_HIT |
1569 | EF_NEW_REVERBERATION |
1570 | EF_NEW_FALLENEMPIRE |
1571 | EF_NEW_FALLENEMPIRE_BOTTOM |
1572 | EF_NEW_FALLENEMPIRE_HIT |
1573 | EF_NEW_GATEOFHELL_CAST |
1574 | EF_NEW_GATEOFHELL_TARGET |
1575 | EF_NEW_GATEOFHELL |
1576 | EF_NEW_HOWLINGOFLION |
1577 | EF_NEW_HOWLINGOFLION_BOTTOM |
1578 | EF_NEW_HOWLINGOFLION_CAST |
1579 | EF_NEW_HOWLINGOFLION_CAST_BOTTOM |
1580 | EF_NEW_HOWLINGOFLION_HIT |
1581 | EF_NEW_METALLICSOUND |
1582 | EF_NEW_METALLICSOUND_BOTTOM |
1583 | EF_NEW_METALLICSOUND_HIT |
1584 | EF_NEW_METALLICSOUND_LINE |
1585 | EF_NEW_REPRODUCE |
1586 | EF_NEW_REPRODUCE_BOTTOM |
1587 | EF_NEW_SOULEXPANSION_CAST |
1588 | EF_NEW_SOULEXPANSION_CAST_BOTTOM |
1589 | EF_NEW_SOULEXPANSION_LOOP |
1590 | EF_NEW_SOULEXPANSION_LOOP_BOTTOM |
1591 | EF_NEW_SOULEXPANSION_HIT |
1592 | EF_NEW_SOULEXPANSION_HIT_BOTTOM |
1593 | EF_NEW_REVERBERATION_HIT |
1594 | EF_NEW_REVERBERATION_NOTE |
1595 | EF_NEW_AROMAOIL |
1596 | EF_NEW_AROMAOIL_BOTTOM |
1597 | EF_NEW_BATHFOAM |
1598 | EF_NEW_BATHFOAM_BOTTOM |
1599 | EF_TETRA_VORTEX_CORE_REUSE |
1600 | EF_GUARD5 |
1601 | EF_MAGIC_CIRCLE_1 |
1602 | EF_BIO5_PLANT_GREEN |
1603 | EF_BIO5_PLANT_BLUE |
1604 | EF_BIO5_PLANT_YELLOW |
1605 | EF_BIO5_PLANT_WHITE |
1606 | EF_BIO5_PLANT_RED |
1607 | EF_GRADE_ENCHANT_INTRO |
1608 | EF_GRADE_ENCHANT_SUCCESS |
1609 | EF_GRADE_ENCHANT_FAILED |
1610 | EF_POK_MAGIC |
1611 | EF_BLUE_WAVE_1 |
1612 | EF_BLUE_WAVE_2 |
1613 | EF_BLUE_WAVE_3 |
1614 | EF_RED_WAVE_1 |
1615 | EF_RED_WAVE_2 |
1616 | EF_RED_WAVE_3 |
1617 | EF_BLACKBUBBLE_SMALL |
1618 | EF_BLACKBUBBLE_MIDIUM |
1619 | EF_BLACKBUBBLE_LARGE |
1620 | EF_NEW_WALLOFTHORN_CAST |
1621 | EF_NEW_WALLOFTHORN_CAST_BOTTOM |
1622 | EF_NEW_EARTHGRAVE_BOTTOM |
1623 | EF_NEW_EARTHGRAVE_HIT |
1624 | EF_NEW_IGNITIONBREAK |
1625 | EF_NEW_IGNITIONBREAK_BOTTOM |
1626 | EF_NEW_IGNITIONBREAK_CAST |
1627 | EF_NEW_JUDEX_CAST |
1628 | EF_NEW_JUDEX_CAST_BOTTOM |
1629 | EF_NEW_JUDEX_CAST_LOOP |
1630 | EF_NEW_JUDEX_CAST_LOOP_BOTTOM |
1631 | EF_NEW_JUDEX_TARGET |
1632 | EF_NEW_JUDEX_TARGET_BOTTOM |
1633 | EF_NEW_JUDEX_LIGHT |
1634 | EF_NEW_JUDEX_LIGHT_BOTTOM |
1635 | EF_NEW_CHAINLIGHTNING_CAST |
1636 | EF_NEW_CHAINLIGHTNING_CAST_BOTTOM |
1637 | EF_NEW_CHAINLIGHTNING_LOCKON |
1638 | EF_NEW_CHAINLIGHTNING_TARGET |
1639 | EF_NEW_MANDRAGORA |
1640 | EF_NEW_MANDRAGORA_BOTTOM |
1641 | EF_NEW_MANDRAGORA_CAST |
1642 | EF_NEW_SOUNDOFDESTRUCTION_CAST |
1643 | EF_NEW_SOUNDOFDESTRUCTION_CAST_BOTTOM |
1644 | EF_NEW_SOUNDOFDESTRUCTION_TARGET |
1645 | EF_NEW_AIMEDBOLT_01 |
1646 | EF_NEW_AIMEDBOLT_05 |
1647 | EF_NEW_AIMEDBOLT_07 |
1648 | EF_NEW_AIMEDBOLT_11 |
1649 | EF_NEW_AIMEDBOLT_CAST_BOTTOM |
1650 | EF_NEW_AIMEDBOLT_END |
1651 | EF_NEW_AIMEDBOLT_TARGET_LOOP |
1652 | EF_NEW_UNLIMIT |
1653 | EF_NEW_UNLIMIT_BOTTOM |
1654 | EF_NEW_EPICLESIS |
1655 | EF_NEW_EPICLESIS_AURA |
1656 | EF_NEW_EPICLESIS_CAST |
1657 | EF_NEW_AXEBOOMERANG |
1658 | EF_NEW_AXEBOOMERANG_CAST |
1659 | EF_NEW_AXEBOOMERANG_CAST_BOTTOM |
1660 | EF_NEW_AXEBOOMERANG_HIT |
1661 | EF_HACKANDSLASH |
1662 | EF_HACKANDSLASH_BOTTOM |
1663 | EF_HACKANDSLASH_HIT |
1664 | EF_NEW_SANCTUARY |
1665 | EF_NEW_SPELLFIST_FIRE |
1666 | EF_NEW_SPELLFIST_FIRE_BOTTOM |
1667 | EF_NEW_SPELLFIST_WATER |
1668 | EF_NEW_SPELLFIST_WATER_BOTTOM |
1669 | EF_NEW_SPELLFIST_WIND |
1670 | EF_STORMSLASH_1 |
1671 | EF_STORMSLASH_2 |
1672 | EF_STORMSLASH_3 |
1673 | EF_STORMSLASH_4 |
1674 | EF_STORMSLASH_5 |
1675 | EF_NEW_CARTBOOST |
1676 | EF_NEW_CARTBOOST_BOTTOM |
1677 | EF_NEW_SAFETYWALL |
1678 | EF_NEW_SONICWAVE |
1679 | EF_NEW_OVERBRAND_01 |
1680 | EF_NEW_OVERBRAND_03 |
1681 | EF_NEW_OVERBRAND_05 |
1682 | EF_NEW_OVERBRAND_06 |
1683 | EF_NEW_OVERBRAND_07 |
1684 | EF_NEW_OVERBRAND_09 |
1685 | EF_NEW_OVERBRAND_11 |
1686 | EF_NEW_OVERBRAND_12 |
1687 | EF_NEW_OVERBRAND_CAST |
1688 | EF_NEW_OVERBRAND_CAST_BOTTOM |
1689 | EF_NEW_OVERBRAND_HIT |
1690 | EF_NEW_WINDCUTTER |
1691 | EF_NEW_WINDCUTTER_BOTTOM_01 |
1692 | EF_NEW_WINDCUTTER_BOTTOM_05 |
1693 | EF_NEW_WINDCUTTER_TARGET |
1694 | EF_SERVANTWEAPON |
1695 | EF_NEW_SERVANTWEAPON_HIT |
1696 | EF_NEW_SERVANTWEAPON_HIT_BOTTOM |
1697 | EF_NEW_SERVANTWEAPON_SHOOT_BOTTOM |
1698 | EF_NEW_POWERSWING_01 |
1699 | EF_NEW_POWERSWING_05 |
1700 | EF_NEW_POWERSWING_07 |
1701 | EF_NEW_POWERSWING_11 |
1702 | EF_NEW_POWERSWING_BOTTOM |
1703 | EF_NEW_VULCANARM |
1704 | EF_NEW_VULCANARM_BOTTOM |
1705 | EF_NEW_VULCANARM_SHOTHOLE |
1706 | EF_NEW_EARTHDRIVE |
1707 | EF_NEW_EARTHDRIVE_BOTTOM |
1708 | EF_NEW_EARTHDRIVE_TARGET |
1709 | EF_NEW_EARTHDRIVE_CAST |
1710 | EF_SERVANT_SIGN |
1711 | EF_SERVANT_SIGN_DOWN |
1712 | EF_SERVANT_SIGN_DOWN_BOTTOM |
1713 | EF_SERVANT_PHANTOM_DOWN |
1714 | EF_SERVANT_PHANTOM_HIT |
1715 | EF_SERVANT_PHANTOM_HIT_BOTTOM |
1716 | EF_SERVANT_PHANTOM_SUB |
1717 | EF_SERVANT_PHANTOM_SUB_BOTTOM |
1718 | EF_SERVANT_DEMOLITION_COLLECT |
1719 | EF_SERVANT_DEMOLITION_HIT |
1720 | EF_SERVANT_DEMOLITION_LEFTDOWN |
1721 | EF_SERVANT_DEMOLITION_RIGHTDOWN |
1722 | EF_DRAGONIC_AURA |
1723 | EF_DRAGONIC_AURA_BOTTOM |
1724 | EF_DRAGONIC_AURA_HIT |
1725 | EF_DRAGONIC_AURA_HIT_BOTTOM |
1726 | EF_DRAGONIC_AURA_BUFF |
1727 | EF_DRAGONIC_AURA_BUFF_BOTTOM |
1728 | EF_MADNESS_CRUSHER |
1729 | EF_MADNESS_CRUSHER_BOTTOM |
1730 | EF_NEW_AUTOSHADOWSPELL |
1731 | EF_NEW_AUTOSHADOWSPELL_BOTTOM |
1732 | EF_DESTRUCTIVE_HURRICANE |
1733 | EF_DESTRUCTIVE_HURRICANE_BOTTOM |
1734 | EF_DESTRUCTIVE_HURRICANE_CAST |
1735 | EF_DESTRUCTIVE_HURRICANE_CAST_BOTTOM |
1736 | EF_DESTRUCTIVE_HURRICANE_CLIMAX |
1737 | EF_DESTRUCTIVE_HURRICANE_HIT |
1738 | EF_DEADLY_PROJECTION_CAST |
1739 | EF_DEADLY_PROJECTION_CAST_BOTTOM |
1740 | EF_DEADLY_PROJECTION_HIT |
1741 | EF_DEADLY_PROJECTION |
1742 | EF_SOUL_VC_STRIKE_CAST |
1743 | EF_SOUL_VC_STRIKE_CAST_BOTTOM |
1744 | EF_SOUL_VC_STRIKE_HIT |
1745 | EF_ROCKDOWN |
1746 | EF_ROCKDOWN_BOTTOM |
1747 | EF_ROCKDOWN_CAST |
1748 | EF_ROCKDOWN_CAST_BOTTOM |
1749 | EF_ROCKDOWN_HIT |
1750 | EF_VIGOR_CAST |
1751 | EF_VIGOR_BUFF |
1752 | EF_UNK_1752 |
1753 | EF_RAIN_OF_CRYSTAL |
1754 | EF_RAIN_OF_CRYSTAL_BOTTOM |
1755 | EF_STORM_CANNON |
1756 | EF_CRIMSONARROW |
1757 | EF_CRIMSON_ARROW_CAST |
1758 | EF_CRIMSON_ARROW_CAST_BOTTOM |
1759 | EF_CRIMSON_ARROW_HIT |
1760 | EF_VIOLENTQUAKE |
1761 | EF_VIOLENT_QUAKE_CAST |
1762 | EF_VIOLENT_QUAKE_CAST_BOTTOM |
1763 | EF_VIOLENT_QUAKE_HIT |
1764 | EF_NEW_CHARGINGPIERCE |
1765 | EF_NEW_CHARGINGPIERCE_CAST |
1766 | EF_NEW_CHARGINGPIERCE_CAST_BOTTOM |
1767 | EF_NEW_CHARGINGPIERCE_HIT |
1768 | EF_ASTRAL_STRIKE |
1769 | EF_ASTRAL_STRIKE_CAST |
1770 | EF_ASTRAL_STRIKE_CAST_BOTTOM |
1771 | EF_MYSTERY_ILLUSION |
1772 | EF_MYSTERY_ILLUSION_BOTTOM |
1773 | EF_MYSTERY_ILLUSION_CAST |
1774 | EF_MYSTERY_ILLUSION_CAST_BOTTOM |
1775 | EF_MYSTERY_ILLUSION_HIT |
1776 | EF_TORNADO_STORM |
1777 | EF_TORNADO_STORM_BOTTOM |
1778 | EF_TORNADO_STORM_CAST |
1779 | EF_TORNADO_STORM_CAST_BOTTOM |
1780 | EF_TORNADO_STORM_HIT |
1781 | EF_FROZEN_SLASH |
1782 | EF_FROZEN_SLASH_CAST |
1783 | EF_FROZEN_SLASH_CAST_BOTTOM |
1784 | EF_FROZEN_SLASH_HIT |
1785 | EF_FROZEN_SLASH_ICE_01 |
1786 | EF_FROZEN_SLASH_ICE_02 |
1787 | EF_FROZEN_SLASH_ICE_03 |
1788 | EF_FROZEN_SLASH_ICE_04 |
1789 | EF_FROZEN_SLASH_ICE_05 |
1790 | EF_FROZEN_SLASH_ICE_06 |
1791 | EF_FROZEN_SLASH_ICE_07 |
1792 | EF_FROZEN_SLASH_ICE_08 |
1793 | EF_VIOLENT_QUAKE_BOTTOM |
1794 | EF_ALL_BLOOM |
1795 | EF_ALL_BLOOM_BOTTOM |
1796 | EF_ALL_BLOOM_CAST |
1797 | EF_ALL_BLOOM_CAST_BOTTOM |
1798 | EF_UNK_1798 |
1799 | EF_ALL_BLOOM_HIT |
1800 | EF_CLIMAX |
1801 | EF_CLIMAX_LIGHT |
1802 | EF_CLIMAX_CAST |
1803 | EF_CLIMAX_CAST_LOOP |
1804 | EF_FLORAL_FLARE_ROAD |
1805 | EF_FLORAL_FLARE_ROAD_CAST |
1806 | EF_FLORAL_FLARE_ROAD_CAST_BOTTOM |
1807 | EF_FLORAL_FLARE_ROAD_HIT |
1808 | EF_MEDIALE_VOTUM |
1809 | EF_MEDIALE_VOTUM_CAST |
1810 | EF_MEDIALE_VOTUM_LOOP |
1811 | EF_ARGUTUS_VITA |
1812 | EF_ARGUTUS_VITA_CAST |
1813 | EF_ARGUTUS_TELUM |
1814 | EF_ARGUTUS_TELUM_CAST |
1815 | EF_PRESENS_ACIES |
1816 | EF_PRESENS_ACIES_CAST |
1817 | EF_NEW_D_MACHINE |
1818 | EF_NEW_D_MACHINE_CAST |
1819 | EF_NEW_D_MACHINE_CAST_BOTTOM |
1820 | EF_NEW_D_MACHINE_START |
1821 | EF_NEW_D_MACHINE_END |
1822 | EF_ARBITRIUM_CAST |
1823 | EF_ARBITRIUM_CAST_BOTTOM |
1824 | EF_ARBITRIUM |
1825 | EF_ARBITRIUM_BOTTOM |
1826 | EF_ARBITRIUM_HIT |
1827 | EF_DANCING_KNIFE_CAST |
1828 | EF_DANCING_KNIFE_CAST_BOTTOM |
1829 | EF_DANCING_KNIFE |
1830 | EF_ABYSS_DAGGER_HIT_1830 |
1831 | EF_NEW_REPARATIO_CAST |
1832 | EF_NEW_REPARATIO_CAST_BOTTOM |
1833 | EF_NEW_REPARATIO |
1834 | EF_NEW_REPARATIO_BOTTOM |
1835 | EF_NEW_REPARATIO_TARGET |
1836 | EF_NEW_REPARATIO_TARGET_BOTTOM |
1837 | EF_SAVAGE_IMPACT |
1838 | EF_ETERNAL_SLASH_HIT_1 |
1839 | EF_A_MACHINE |
1840 | EF_A_MACHINE_CAST |
1841 | EF_UNK_1841 |
1842 | EF_A_MACHINE_HIT |
1843 | EF_UNK_1843 |
1844 | EF_UNK_1844 |
1845 | EF_UNK_1845 |
1846 | EF_EFFLIGO |
1847 | EF_EFFLIGO_BOTTOM |
1848 | EF_EFFLIGO_HIT |
1849 | EF_COMPETENTIA |
1850 | EF_COMPETENTIA_BOTTOM |
1851 | EF_UNK_1851 |
1852 | EF_COMPETENTIA_LOOP |
1853 | EF_COMPETENTIA_LOOP_BOTTOM |
1854 | EF_CRYSTAL_IMPACT |
1855 | EF_CRYSTAL_IMPACT_BOTTOM |
1856 | EF_CRYSTAL_IMPACT_CAST |
1857 | EF_CRYSTAL_IMPACT_CAST_BOTTOM |
1858 | EF_CRYSTAL_IMPACT_HIT |
1859 | EF_CRYSTAL_IMPACT_BUFF |
1860 | EF_RELIGIO |
1861 | EF_RELIGIO_CAST |
1862 | EF_NEW_ENCHANTING_SHADOW |
1863 | EF_NEW_ENCHANTING_SHADOW_BOTTOM |
1864 | EF_FATAL_SHADOW_CROW |
1865 | EF_FATAL_SHADOW_CROW_BOTTOM |
1866 | EF_FATAL_SHADOW_CROW_HIT |
1867 | EF_SHADOW_EXCEED |
1868 | EF_SHADOW_EXCEED_CAST |
1869 | EF_DROPITEM_BLUE |
1870 | EF_DROPITEM_GREEN |
1871 | EF_DROPITEM_RED |
1872 | EF_NEW_PNEUMA |
1873 | EF_DEEP_BLIND_TRAP_CAST |
1874 | EF_DEEP_BLIND_TRAP |
1875 | EF_DEEP_BLIND_TRAP_HIT |
1876 | EF_NEW_SW_CAST |
1877 | EF_SWIFT_TRAP_CAST |
1878 | EF_SWIFT_TRAP |
1879 | EF_SWIFT_TRAP_HIT |
1880 | EF_SOLID_TRAP_CAST |
1881 | EF_SOLID_TRAP_CAST_BOTTOM |
1882 | EF_SOLID_TRAP |
1883 | EF_SOLID_TRAP_HIT |
1884 | EF_NEW_RUSH_QUAKE |
1885 | EF_NEW_RUSH_QUAKE_BOTTOM |
1886 | EF_NEW_RUSH_QUAKE_HIT |
1887 | EF_BENEDICTUM |
1888 | EF_BENEDICTUM_CAST |
1889 | EF_BENEDICTUM_CAST_BOTTOM |
1890 | EF_STRATUM_TREMOR_CAST |
1891 | EF_STRATUM_TREMOR_CAST_BOTTOM |
1892 | EF_STRATUM_TREMOR_HIT |
1893 | EF_STRATUM_TREMOR |
1894 | EF_STRATUM_TREMOR_BOTTOM |
1895 | EF_IMPACT_CRATER |
1896 | EF_IMPACT_CRATER_BOTTOM |
1897 | EF_UNK_1897 |
1898 | EF_IMPACT_CRATER_HIT |
1899 | EF_WIND_SIGN |
1900 | EF_WIND_SIGN_LOOP |
1901 | EF_ABR_MOTHER_CAST |
1902 | EF_ABR_MOTHER |
1903 | EF_ABR_MOTHER_01 |
1904 | EF_ABR_MOTHER_02 |
1905 | EF_HAWK_RUSH |
1906 | EF_ABR_INFINITY |
1907 | EF_ABR_INFINITY_BOTTOM |
1908 | EF_ABR_INFINITY_CAST |
1909 | EF_ABR_INFINITY_HIT |
1910 | EF_ABR_INFINITY_RING |
1911 | EF_PETITIO |
1912 | EF_ETERNAL_SLASH |
1913 | EF_ETERNAL_SLASH_COUNT |
1914 | EF_ETERNAL_SLASH_HIT_2 |
1915 | EF_NEW_D_CANNON |
1916 | EF_NEW_D_CANNON_CAST |
1917 | EF_NEW_D_CANNON_HIT |
1918 | EF_NEW_D_CANNON_ENTITY |
1919 | EF_FLAME_TRAP |
1920 | EF_UNK_1920 |
1921 | EF_FLAME_TRAP_CAST |
1922 | EF_FLAME_TRAP_HIT |
1923 | EF_FLAME_TRAP_RING |
1924 | EF_NEW_DILECTIO_HEAL |
1925 | EF_NEW_DILECTIO_HEAL_CAST |
1926 | EF_NEW_DILECTIO_HEAL_CAST_BOTTOM |
1927 | EF_NEW_DILECTIO_HEAL_TARGET |
1928 | EF_NEW_DILECTIO_HEAL_TARGET_BOTTOM |
1929 | EF_NEW_PRAMEN_BOTTOM |
1930 | EF_NEW_PRAMEN_CAST |
1931 | EF_NEW_PRAMEN |
1932 | EF_NEW_PRAMEN_RING |
1933 | EF_NEW_POTENT_VENOM |
1934 | EF_NEW_BATTLE_W |
1935 | EF_NEW_BATTLE_W_CAST |
1936 | EF_NEW_BATTLE_W_BOTTOM |
1937 | EF_NEW_BATTLE_W_HIT |
1938 | EF_NEW_BATTLE_W_ENTITY |
1939 | EF_NEW_AXE_STOMP_HIT |
1940 | EF_NEW_AXE_STOMP_BOTTOM |
1941 | EF_NEW_AXE_STOMP |
1942 | EF_NEW_AXE_STOMP_12 |
1943 | EF_NEW_AXE_STOMP_01 |
1944 | EF_NEW_AXE_STOMP_03 |
1945 | EF_NEW_AXE_STOMP_05 |
1946 | EF_NEW_AXE_STOMP_06 |
1947 | EF_NEW_AXE_STOMP_08 |
1948 | EF_NEW_AXE_STOMP_09 |
1949 | EF_NEW_AXE_STOMP_11 |
1950 | EF_CRESCIVEBOLT_CAST |
1951 | EF_CRESCIVEBOLT |
1952 | EF_CRESCIVEBOLT_HIT |
1953 | EF_SHADOW_STAB |
1954 | EF_ETERNAL_SLASH_HIT |
1955 | EF_SHADOW_STAB_HIT2 |
1956 | EF_UNK_1956 |
1957 | EF_PNEUMATICUS_PROCELLA |
1958 | EF_PNEUMATICUS_PROCELLA_CAST |
1959 | EF_PNEUMATICUS_PROCELLA_RING |
1960 | EF_CALUMITYGALE |
1961 | EF_CALUMITYGALE_CAST |
1962 | EF_CALUMITYGALE_LOOP |
1963 | EF_SINCERE_FAITH_RING |
1964 | EF_SINCERE_FAITH |
1965 | EF_SINCERE_FAITH_BOTTOM |
1966 | EF_ABYSS_DAGGER |
1967 | EF_ABYSS_DAGGER_HIT |
1968 | EF_HAWK_BOOMERANG |
1969 | EF_HAWK_BOOMERANG_CAST |
1970 | EF_HAWK_BOOMERANG_HIT |
1971 | EF_HAWK_BOOMERANG_START |
1972 | EF_GALE_STORM_CAST |
1973 | EF_GALE_STORM |
1974 | EF_GALE_STORM_HIT |
1975 | EF_FIRST_FAITH_POWER |
1976 | EF_FIRST_FAITH_POWER_CAST |
1977 | EF_FIRST_FAITH_POWER_START |
1978 | EF_JUDGE |
1979 | EF_JUDGE_CAST |
1980 | EF_JUDGE_START |
1981 | EF_JUDGE_AURA |
1982 | EF_THIRD_EXOR_FLAME |
1983 | EF_THIRD_EXOR_FLAME_CAST |
1984 | EF_THIRD_EXOR_FLAME_START |
1985 | EF_THIRD_EXOR_FLAME_AURA |
1986 | EF_POWERFUL_FAITH_RING |
1987 | EF_POWERFUL_FAITH |
1988 | EF_OLEUM_SANCTUM |
1989 | EF_OLEUM_SANCTUM_BOTTOM |
1990 | EF_OLEUM_SANCTUM_HIT |
1991 | EF_OLEUM_SANCTUM_LOOP |
1992 | EF_INCREASING_ACTIVITY |
1993 | EF_INCREASING_ACTIVITY_CAST |
1994 | EF_INCREASING_ACTIVITY_CAST_BOTTOM |
1995 | EF_EXPLOSION_BLASTER |
1996 | EF_EXPLOSION_BLASTER_BOTTOM |
1997 | EF_EXPLOSION_BLASTER_HIT |
1998 | EF_FIRM_FAITH_RING |
1999 | EF_FIRM_FAITH |
2000 | EF_MYSTICSYMPHONY |
2001 | EF_MYSTICSYMPHONY_CAST |
2002 | EF_MYSTICSYMPHONY_NOTE |
2003 | EF_ACTIVITY_BURN |
2004 | EF_ACTIVITY_BURN_CAST |
2005 | EF_ACTIVITY_BURN_CAST_BOTTOM |
2006 | EF_KVASIRSONATA |
2007 | EF_KVASIRSONATA_CAST |
2008 | EF_KVASIRSONATA_CAST_BOTTOM |
2009 | EF_SERPENS_BOTTOM |
2010 | EF_SERPENS_CAST |
2011 | EF_SERPENS_CAST_BOTTOM |
2012 | EF_SERPENS_HIT |
2013 | EF_SERPENS_SHIELD |
2014 | EF_CHAIN_REACTION_SHOT_CAST |
2015 | EF_CHAIN_REACTION_SHOT_CAST_BOTTOM |
2016 | EF_ETERNAL_SLASH_HIT_3 |
2017 | EF_CHAIN_REACTION_SHOT_HITSUB |
2018 | EF_CHAIN_REACTION_SHOT |
2019 | EF_DILUVIO_ICE |
2020 | EF_DILUVIO_ICE_BOTTOM |
2021 | EF_DILUVIO_CAST |
2022 | EF_DILUVIO_CAST_BOTTOM |
2023 | EF_DILUVIO_HIT |
2024 | EF_DILUVIO_ARMOR |
2025 | EF_SPELL_ENCHANTING |
2026 | EF_DIAMOND_STORM |
2027 | EF_DIAMOND_STORM_BOTTOM |
2028 | EF_DIAMOND_STORM_CAST |
2029 | EF_DIAMOND_STORM_CAST_BOTTOM |
2030 | EF_DIAMOND_STORM_HIT |
2031 | EF_VENOM_SWAMP_BOTTOM |
2032 | EF_VENOM_SWAMP_CAST |
2033 | EF_VENOM_SWAMP_CAST_BOTTOM |
2034 | EF_VENOM_SWAMP_HIT |
2035 | EF_ARDOR |
2036 | EF_ARDOR_BOTTOM |
2037 | EF_ARDOR_CAST |
2038 | EF_ARDOR_CAST_BOTTOM |
2039 | EF_ARDOR_HIT |
2040 | EF_ARDOR_FLAMEARMOR |
2041 | EF_LIGHTNING_LAND |
2042 | EF_LIGHTNING_LAND_BOTTOM |
2043 | EF_LIGHTNING_LAND_CAST |
2044 | EF_LIGHTNING_LAND_CAST_BOTTOM |
2045 | EF_LIGHTNING_LAND_HIT |
2046 | EF_ROSEBLOSSOM_CAST |
2047 | EF_ROSEBLOSSOM_CAST_BOTTOM |
2048 | EF_ROSEBLOSSOM_HIT |
2049 | EF_ROSEBLOSSOM_ROSE |
2050 | EF_ROSEBLOSSOM_SHOT |
2051 | EF_FIRST_BRAND |
2052 | EF_FIRST_BRAND_AURA |
2053 | EF_FIRST_BRAND_HIT |
2054 | EF_FIRST_BRAND_START |
2055 | EF_CONFLAGRATION |
2056 | EF_CONFLAGRATION_BOTTOM |
2057 | EF_CONFLAGRATION_CAST |
2058 | EF_CONFLAGRATION_CAST_BOTTOM |
2059 | EF_CONFLAGRATION_HIT |
2060 | EF_SOUND_BLEND |
2061 | EF_SOUND_BLEND_CAST |
2062 | EF_SOUND_BLEND_CAST_BOTTOM |
2063 | EF_SOUND_BLEND_RED |
2064 | EF_METALLIC_FURY |
2065 | EF_JAWAII_SERENADE |
2066 | EF_JAWAII_SERENADE_CAST |
2067 | EF_JAWAII_SERENADE_CAST_BOTTOM |
2068 | EF_PRONMARCH |
2069 | EF_PRONMARCH_CAST |
2070 | EF_PRONMARCH_CAST_BOTTOM |
2071 | EF_RHYTHMSHOOTING_CAST |
2072 | EF_RHYTHMSHOOTING_CAST_BOTTOM |
2073 | EF_RHYTHMSHOOTING_HIT |
2074 | EF_RHYTHMSHOOTING_SHOT |
2075 | EF_NIFLHEIM |
2076 | EF_NIFLHEIM_CAST |
2077 | EF_UNK_2077 |
2078 | EF_SECOND_FAITH |
2079 | EF_SECOND_FAITH_AURA |
2080 | EF_SECOND_FAITH_HIT |
2081 | EF_SECOND_FAITH_START |
2082 | EF_SECOND_JUDGEMENT |
2083 | EF_SECOND_FLAME |
2084 | EF_SECOND_FLAME_BOTTOM |
2085 | EF_THIRD_FLAME_BOMB |
2086 | EF_THIRD_FLAME_BOMB_BOTTOM |
2087 | EF_ABYSS_STRIKE |
2088 | EF_ABYSS_STRIKE_BOTTOM |
2089 | EF_ABYSS_STRIKE_CAST |
2090 | EF_ABYSS_STRIKE_CAST_BOTTOM |
2091 | EF_ABYSS_STRIKE_GROUND |
2092 | EF_ABYSS_STRIKE_GROUND_BOTTOM |
2093 | EF_ABYSS_STRIKE_HIT |
2094 | EF_MASSIVE_FLAME_BLASTER |
2095 | EF_MASSIVE_FLAME_BLASTER_HIT |
2096 | EF_MASSIVE_FLAME_BLASTER_HIT_BOTTOM |
2097 | EF_THIRD_CONSECRATION |
2098 | EF_PROCELLA |
2099 | EF_PROCELLA_BOTTOM |
2100 | EF_PROCELLA_CAST |
2101 | EF_PROCELLA_CAST_BOTTOM |
2102 | EF_PROCELLA_HIT |
2103 | EF_PROCELLA_STORM |
2104 | EF_TERREMOTUS |
2105 | EF_TERREMOTUS_CAST |
2106 | EF_TERREMOTUS_CAST_BOTTOM |
2107 | EF_TERREMOTUS_HIT |
2108 | EF_TERREMOTUS_PROTECT |
2109 | EF_UNK_2109 |
2110 | EF_FROM_THE_ABYSS |
2111 | EF_ABYSS_STRIKE_HIT_2 |
2112 | EF_THIRD_PUNISH |
2113 | EF_THIRD_PUNISH_BOTTOM |
2114 | EF_FRENZY_SHOT |
2115 | EF_FRENZY_SHOT_HIT |
2116 | EF_GEF_NOCTURN |
2117 | EF_GEF_NOCTURN_CAST |
2118 | EF_GEF_NOCTURN_CAST_BOTTOM |
2119 | EF_ROKI_CAPRICCIO |
2120 | EF_ROKI_CAPRICCIO_CAST |
2121 | EF_ROKI_CAPRICCIO_CAST_BOTTOM |
2122 | EF_MUSICAL_INTERLUDE |
2123 | EF_MUSICAL_INTERLUDE_CAST |
2124 | EF_AIN_RHAPSODY |
2125 | EF_AIN_RHAPSODY_CAST |
2126 | EF_ABYSS_SLAYER |
2127 | EF_ABYSS_SLAYER_CAST |
2128 | EF_ABYSS_SLAYER_CAST_BOTTOM |
2129 | EF_ABYSS_SQUARE |
2130 | EF_ABYSS_SQUARE_BOTTOM |
2131 | EF_ABYSS_DAGGER_HIT_2 |
2132 | EF_DEFT_STAB |
2133 | EF_TERRA_DRIVE |
2134 | EF_TERRA_DRIVE_BOTTOM |
2135 | EF_TERRA_DRIVE_CAST |
2136 | EF_TERRA_DRIVE_CAST_BOTTOM |
2137 | EF_TERRA_DRIVE_HIT |
2138 | EF_ELEMENTAL_BUSTER_CAST |
2139 | EF_ELEMENTAL_BUSTER_FIRE |
2140 | EF_ELEMENTAL_BUSTER_FIRE_BOTTOM |
2141 | EF_ELEMENTAL_BUSTER_FIRE_HIT |
2142 | EF_ELEMENTAL_BUSTER_LAND |
2143 | EF_ELEMENTAL_BUSTER_LAND_BOTTOM |
2144 | EF_ELEMENTAL_BUSTER_LAND_HIT |
2145 | EF_ELEMENTAL_BUSTER_POISON |
2146 | EF_ELEMENTAL_BUSTER_POISON_BOTTOM |
2147 | EF_ELEMENTAL_BUSTER_POISON_HIT |
2148 | EF_ELEMENTAL_BUSTER_WATER |
2149 | EF_ELEMENTAL_BUSTER_WATER_BOTTOM |
2150 | EF_ELEMENTAL_BUSTER_WATER_HIT |
2151 | EF_ELEMENTAL_BUSTER_WIND |
2152 | EF_ELEMENTAL_BUSTER_WIND_BOTTOM |
2153 | EF_ELEMENTAL_BUSTER_WIND_HIT |
2154 | EF_UNLUCKY_RUSH |
2155 | EF_UNLUCKY_RUSH_CAST |
2156 | EF_ABYSS_DAGGER_HIT_3 |
2157 | EF_OVERSLASH |
2158 | EF_OVERSLASH_BOTTOM |
2159 | EF_OVERSLASH_CAST |
2160 | EF_OVERSLASH_HIT |
2161 | EF_ADVANCED_PROTECTION |
2162 | EF_ADVANCED_PROTECTION_BOTTOM |
2163 | EF_ADVANCED_PROTECTION_CAST |
2164 | EF_ADVANCED_PROTECTION_CAST_BOTTOM |
2165 | EF_CROSS_RAIN |
2166 | EF_CROSS_RAIN_BOTTOM |
2167 | EF_CROSS_RAIN_CAST |
2168 | EF_CROSS_RAIN_CAST_BOTTOM |
2169 | EF_GUARD_STANCE |
2170 | EF_GUARD_STANCE_CAST |
2171 | EF_GUARD_STANCE_CAST_BOTTOM |
2172 | EF_ATTACK_STANCE |
2173 | EF_ATTACK_STANCE_CAST |
2174 | EF_ATTACK_STANCE_CAST_BOTTOM |
2175 | EF_GRAND_JUDGEMENT |
2176 | EF_GRAND_JUDGEMENT_BOTTOM |
2177 | EF_GRAND_JUDGEMENT_BUFF |
2178 | EF_GRAND_JUDGEMENT_CAST |
2179 | EF_GRAND_JUDGEMENT_CAST_BOTTOM |
2180 | EF_HOLY_SHIELD_CAST |
2181 | EF_HOLY_SHIELD |
2182 | EF_HOLY_SHIELD_LOOP |
2183 | EF_SHIELD_SHOOTING |
2184 | EF_SHIELD_SHOOTING_CAST |
2185 | EF_SHIELD_SHOOTING_HIT |
2186 | EF_THE_W_PROTECTION |
2187 | EF_THE_W_PROTECTION_CAST |
2188 | EF_GUARDIANSHIELD |
2189 | EF_GUARDIANSHIELD_BOTTOM |
2190 | EF_GUARDIANSHIELD_SUB |
2191 | EF_JUDGEMENT_CROSS |
2192 | EF_JUDGEMENT_CROSS_BOTTOM |
2193 | EF_JUDGEMENT_CROSS_CAST |
2194 | EF_JUDGEMENT_CROSS_CAST_BOTTOM |
2195 | EF_JUDGEMENT_CROSS_SHOT |
2196 | EF_REBOUND_SHIELD |
2197 | EF_REBOUND_SHIELD_BOTTOM |
2198 | EF_REBOUND_SHIELD_CAST |
2199 | EF_REBOUND_SHIELD_CAST_BOTTOM |
2200 | EF_ULTIMATESACRIFICE |
2201 | EF_ULTIMATESACRIFICE_BOTTOM |
2202 | EF_ULTIMATESACRIFICE_SHINE |
2203 | EF_UNK_2203 |
2204 | EF_ACIDIFIED_ZONE_FIRE_CAST |
2205 | EF_ACIDIFIED_ZONE_FIRE_CAST_BOTTOM |
2206 | EF_ACIDIFIED_ZONE_FIRE |
2207 | EF_ACIDIFIED_ZONE_FIRE_HIT |
2208 | EF_ACIDIFIED_ZONE_FIRE_START |
2209 | EF_ACIDIFIED_ZONE_FIRE_START_BOTTOM |
2210 | EF_ACIDIFIED_ZONE_FIRE_LOOP |
2211 | EF_ACIDIFIED_ZONE_FIRE_LOOP_BOTTOM |
2212 | EF_ACIDIFIED_ZONE_WATER_CAST |
2213 | EF_ACIDIFIED_ZONE_WATER_CAST_BOTTOM |
2214 | EF_ACIDIFIED_ZONE_WATER |
2215 | EF_ACIDIFIED_ZONE_WATER_HIT |
2216 | EF_ACIDIFIED_ZONE_WATER_START |
2217 | EF_ACIDIFIED_ZONE_WATER_START_BOTTOM |
2218 | EF_ACIDIFIED_ZONE_WATER_LOOP |
2219 | EF_ACIDIFIED_ZONE_WATER_LOOP_BOTTOM |
2220 | EF_ACIDIFIED_ZONE_WIND_CAST |
2221 | EF_ACIDIFIED_ZONE_WIND_CAST_BOTTOM |
2222 | EF_ACIDIFIED_ZONE_WIND |
2223 | EF_ACIDIFIED_ZONE_WIND_HIT |
2224 | EF_ACIDIFIED_ZONE_WIND_START |
2225 | EF_ACIDIFIED_ZONE_WIND_START_BOTTOM |
2226 | EF_ACIDIFIED_ZONE_WIND_LOOP |
2227 | EF_ACIDIFIED_ZONE_WIND_LOOP_BOTTOM |
2228 | EF_ACIDIFIED_ZONE_GROUND_CAST |
2229 | EF_ACIDIFIED_ZONE_GROUND_CAST_BOTTOM |
2230 | EF_ACIDIFIED_ZONE_GROUND |
2231 | EF_ACIDIFIED_ZONE_GROUND_HIT |
2232 | EF_ACIDIFIED_ZONE_GROUND_START |
2233 | EF_ACIDIFIED_ZONE_GROUND_START_BOTTOM |
2234 | EF_ACIDIFIED_ZONE_GROUND_LOOP |
2235 | EF_ACIDIFIED_ZONE_GROUND_LOOP_BOTTOM |
2236 | EF_HELLTREE_CAST |
2237 | EF_HELLTREE_CAST_BOTTOM |
2238 | EF_HELLTREE_DUSTY |
2239 | EF_HELLTREE_HOWLING |
2240 | EF_RESEARCH_REPORT_RING |
2241 | EF_RESEARCH_REPORT |
2242 | EF_RESEARCH_REPORT_CAST |
2243 | EF_RESEARCH_REPORT_CAST_BOTTOM |
2244 | EF_STATE_LASSITUDE |
2245 | EF_STATE_SWOONING |
2246 | EF_STATE_HOLYFLAME |
2247 | EF_WOODEN_WARRIOR_CAST |
2248 | EF_WOODEN_WARRIOR_CAST_BOTTOM |
2249 | EF_WOODEN_WARRIOR_RING |
2250 | EF_WOODEN_WARRIOR_ATTACK |
2251 | EF_WOODEN_WARRIOR_ATTACK_HIT |
2252 | EF_WOODEN_WARRIOR_THROWROCK |
2253 | EF_WOODEN_WARRIOR_THROWROCK_HIT |
2254 | EF_WOODEN_FAIRY_CAST |
2255 | EF_WOODEN_FAIRY_RING |
2256 | EF_WOODEN_FAIRY_CAST_BOTTOM |
2257 | EF_WOODEN_FAIRY_DUSTY |
2258 | EF_SERPENS_DEEP_POISONING |
2259 | EF_SERPENS_DEEP_POISONING_BOTTOM |
2260 | EF_DILUVIO_COLD_FORCE |
2261 | EF_DILUVIO_COLD_FORCE_BOTTOM |
2262 | EF_ARDOR_FLAMETECHNIC |
2263 | EF_ARDOR_FLAMETECHNIC_BOTTOM |
2264 | EF_PROCELLA_GRACE_BREEZE |
2265 | EF_PROCELLA_GRACE_BREEZE_BOTTOM |
2266 | EF_TERREMOTUS_EARTH_CARE |
2267 | EF_TERREMOTUS_EARTH_CARE_BOTTOM |
2268 | EF_STATE_LIGHTNINGSTRIKE |
2269 | EF_STATE_CONFLAGRATION |
2270 | EF_STATE_FROSTBITE |
2271 | EF_STATE_FROSTBITE_FINISH |
2272 | EF_FROSTBITE_SCREEN |
2273 | EF_STATE_CRYSTALLIZATION |
2274 | EF_STATE_DEADLYPOISON |
2275 | EF_LEVEL4TH |
2276 | EF_LEVEL4TH_SUB |
2277 | EF_UNK_2277 |
2278 | EF_UNK_2278 |
2279 | EF_THIRD_CONSECRATION_BOTTOM |
2280 | EF_SERVANT_SIGN_BOTTOM |
2281 | EF_UNK_2281 |
2282 | EF_UNK_2282 |
2283 | EF_UNK_2283 |
2284 | EF_UNK_2284 |
2285 | EF_UNK_2285 |
2286 | EF_UNK_2286 |
2287 | EF_UNK_2287 |
2288 | EF_STATUS_CRATE_UP |
2289 | EF_STATUS_CRATE_DOWN |
2290 | EF_STATUS_HPLUS_UP |
2291 | EF_STATUS_HPLUS_DOWN |
2292 | EF_STATUS_MRES_UP |
2293 | EF_STATUS_MRES_DOWN |
2294 | EF_STATUS_PATK_UP |
2295 | EF_STATUS_PATK_DOWN |
2296 | EF_STATUS_RES_UP |
2297 | EF_STATUS_RES_DOWN |
2298 | EF_STATUS_SMATK_UP |
2299 | EF_STATUS_SMATK_DOWN |
2300 | EF_STATUS_PATK_SMATK_UP |
2301 | EF_UNK_2301 |
2302 | EF_NPC_KILLING_AURA |
2303 | EF_NPC_KILLING_AURA_END |
2304 | EF_NPC_KILLING_AURA_HIT |
2305 | EF_NPC_CURSE_OF_RED_CUBE |
2306 | EF_NPC_CURSE_OF_BLUE_CUBE |
2307 | EF_UNK_2307 |
2308 | EF_NPC_CANE_OF_EVIL_EYE |
2309 | EF_UNK_2309 |
2310 | EF_UNK_2310 |
2311 | EF_UI_ENCHANT_INTRO_YELLOW |
2312 | EF_UI_ENCHANT_SUCCESS |
2313 | EF_UI_ENCHANT_FAIL |
2314 | EF_UI_ENCHANT_INTRO_BLUE |
2315 | EF_UI_LEVELUP_SUCCESS |
2316 | EF_UI_LEVELUP_FAIL |
2317 | EF_UI_ENCHANT_INTRO_GREEN |
2318 | EF_UI_RESET_SUCCESS |
2319 | EF_UI_RESET_FAIL |
2320 | EF_TOXIN_OF_MANDARA_BOMB |
2321 | EF_TOXIN_OF_MANDARA_BOMB_BOTTOM |
2322 | EF_TOXIN_OF_MANDARA_SHOCK |
2323 | EF_NEEDLE_STINGER |
2324 | EF_NEEDLE_STINGER_BOTTOM |
2325 | EF_NEEDLE_STINGER_HIT |
2326 | EF_ABSOLUTE_ZEPHYR |
2327 | EF_ABSOLUTE_ZEPHYR_BOTTOM |
2328 | EF_ABSOLUTE_ZEPHYR_HIT |
2329 | EF_TWISTER_CUTTER |
2330 | EF_TWISTER_CUTTER_HIT |
2331 | EF_HEILIGE_PFERD |
2332 | EF_HEILIGE_PFERD_BOTTOM |
2333 | EF_HEILIGE_PFERD_CAST |
2334 | EF_GOLDENE_TONE |
2335 | EF_GLANZEN_SPIES |
2336 | EF_GLANZEN_SPIES_HIT |
2337 | EF_BLAZING_AND_FURIOUS |
2338 | EF_THE_ONE_FIGHTER_RISES |
2339 | EF_THE_ONE_FIGHTER_RISES_BOTTOM |
2340 | EF_TEMPERING |
2341 | EF_BLAST_FORGE |
2342 | EF_BLAST_FORGE_HIT |
2343 | EF_UNK_2343 |
2344 | EF_UNK_2344 |
2345 | EF_UNK_2345 |
2346 | EF_POK_94 |
2347 | EF_POK_95 |
2348 | EF_SKE_TWINKLING_GALAXY |
2349 | EF_UNK_2349 |
2350 | EF_SKE_STAR_CANNON |
2351 | EF_NW_GRENADES_DROPPING |
2352 | EF_SS_FUUMASHOUAKU |
2353 | EF_UNK_2353 |
2354 | EF_NW_MISSION_BOMBARD |
2355 | EF_UNK_2355 |
2356 | EF_POK_96 |
2357 | EF_POK_97 |
2358 | EF_POK_98 |
2359 | EF_POK_99 |
2360 | EF_POK_100 |
2361 | EF_POK_101 |
2362 | EF_POK_102 |
2363 | EF_POK_103 |
2364 | EF_POK_104 |
2365 | EF_POK_105 |
2366 | EF_HN_JUPITEL_THUNDER_STORM |
2367 | EF_BEGINSPELL_RING_YELLOW |
2368 | EF_BEGINSPELL_SWIRL |
2369 | EF_BEGINSPELL_RING_WHITE |
2370 | EF_UNK_2370 |
2371 | EF_TETRA_VORTEX_WATER_SUB_2 |
2372 | EF_TETRA_VORTEX_EARTH_SUB_2 |
2373 | EF_VOLCANO_BLACK |
2374 | EF_CHANGE_SIZE |
2375 | EF_UNK_2375 |
2376 | EF_NPC_20TH_CRYSTAL_S |
2377 | EF_NPC_20TH_CRYSTAL_M |
2378 | EF_NPC_20TH_CRYSTAL_L |
2379 | EF_NPC_GATE_GREEN_1 |
2380 | EF_NPC_GATE_PURPLE_1 |
2381 | EF_NPC_GATE_RED_1 |
2382 | EF_20TH_FIREWORK |
2383 | EF_NPC_GATE_GREEN_2 |
2384 | EF_NPC_GATE_PURPLE_2 |
2385 | EF_NPC_GATE_RED_2 |
2386 | EF_NPC_GATE_GREEN_3 |
2387 | EF_NPC_GATE_PURPLE_3 |
2388 | EF_NPC_GATE_RED_3 |
2389 | EF_NPC_GATE_SKYBLUE |
2390 | EF_UNK_2390 |
2391 | EF_UNK_2391 |
2392 | EF_UNK_2392 |
2393 | EF_UNK_2393 |
2394 | EF_SERPENT_SHADOW |
2395 | EF_RUNE_ACTIVE_FINISH |
2396 | EF_RUNESET_ACTIVE |
2397 | EF_RUNESET_UPGRADE_SUCCESS |
2398 | EF_RUNESET_UPGRADE_FAIL |
2399 | EF_RUNE_BROKEN |
2400 | EF_UNK_2400 |
2401 | EF_ALPHA_DOWN_ANIM |
2402 | EF_GLOW_BLACK |
2403 | EF_NEW_BATTLE_W_HIT_2 |
2404 | EF_UNK_2404 |
2405 | EF_NEW_PRAMEN_REUSE |
2406 | EF_THE_W_PROTECTION_REUSE |
2407 | EF_ELEMENTAL_BUSTER_FIRE_REUSE |
2408 | EF_DESTRUCTIVE_HURRICANE_BOTTOM_REUSE |
2409 | EF_CRYSTAL_IMPACT_BOTTOM_REUSE |
2410 | EF_NEW_JUDEX_TARGET_REUSE |
2411 | EF_UNK_2411 |
2412 | EF_UNK_2412 |
2413 | EF_UNK_2413 |
2414 | EF_UNK_2414 |
2415 | EF_UNK_2415 |
2416 | EF_ABC_CHASING_LINE |
2417 | EF_ABC_CROSSIMPACT_LINE |
2418 | EF_UNK_2418 |
2419 | EF_UNK_2419 |
2420 | EF_VIOLEN_HIT |
2421 | EF_RUNE_SLOT_SMALL |
2422 | EF_RUNE_SLOT_BIG |
2423 | EF_UNK_2423 |
2424 | EF_C_AURA_OF_GHOST_S |
2425 | EF_WH_WILD_WALK |
2426 | EF_FORCE_ANIM_27 |
2427 | EF_HEAL_BLUE_2 |
2428 | EF_ATQUE_POENITENTIA |
2429 | EF_PERM_FROST_OBLIVION |
2430 | EF_C_GUIDE_OF_DEAD_TEXT |
2431 | EF_C_MEDJED_TEXT |
2432 | EF_UNK_2432 |
2433 | EF_UNK_2433 |
2434 | EF_UNK_2434 |
2435 | EF_UNK_2435 |
2436 | EF_RG_COIN_BLUE |
2437 | EF_RG_COIN_BLUE_2 |
2438 | EF_UNK_2438 |
2439 | EF_CRUEL_BITE_LINE |
2440 | EF_UNK_2440 |
2441 | EF_UNK_2441 |
2442 | EF_QUILL_SPEAR_LINE |
2443 | EF_C_2025ROSFESTA |
2444 | EF_UNK_2444 |
2445 | EF_UNK_2445 |
2446 | EF_UNK_2446 |
2447 | EF_UNK_2447 |
2448 | EF_UNK_2448 |
2449 | EF_UNK_2449 |
2450 | EF_UNK_2450 |
2451 | EF_UNK_2451 |
2452 | EF_UNK_2452 |
2453 | EF_UNK_2453 |
2454 | EF_UNK_2454 |
2455 | EF_UNK_2455 |
2456 | EF_UNK_2456 |
2457 | EF_UNK_2457 |
2458 | EF_S_BEELZEBUB_WING |
2460 | EF_DK_SERVANTWEAPON |
2461 | EF_DK_CHARGINGPIERCE |
2462 | EF_IG_CROSS_RAIN |
2463 | EF_UNK_2463 |
2464 | EF_UNK_2464 |
2465 | EF_UNK_2465 |
2466 | EF_KR_CHOP_CHOP |
2467 | EF_SHC_SHADOW_EXCEED |
2468 | EF_UNK_2468 |
2469 | EF_UNK_2469 |
2470 | EF_UNK_2470 |
2471 | EF_UNK_2471 |
2472 | EF_UNK_2472 |
2473 | EF_UNK_2473 |
2474 | EF_UNK_2474 |
2477 | EF_UNK_2477 |
2478 | EF_UNK_2478 |
2479 | EF_UNK_2479 |
2480 | EF_UNK_2480 |
2481 | EF_UNK_2481 |
2482 | EF_UNK_2482 |
2483 | EF_UNK_2483 |