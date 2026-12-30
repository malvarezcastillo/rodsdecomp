import json
import struct
from functools import cache
from pathlib import Path


# The game doesn't load the largest Lua tables itself. Their data is in binary tables (script/dbs/*.ldb), which the
# developers generated from the same scripts. This module repeats that step.

# Suffix of the files, for Japanese, English and Korean. The USA version only uses the English ones.
LANGUAGES = ("", "_u", "_h")
ITEM_TYPES = ("Consumption", "Sundries", "Card", "Knife", "OneHandSword", "TwoHandSword", "OneHandSpear", "TwoHandSpear",
              "OneHandAx", "TwoHandAx", "Club", "Rod", "Bow", "Katar", "Book", "Arrow", "Shield", "Helmet", "Armor",
              "Cloak", "Shoes", "Accessory", "Event")
WEAPON_TYPES = ITEM_TYPES[3:15]
# In the order of the jobs
SKILL_TREES = ("nov", "swo_kni", "mag_wiz", "arc_hun", "aco_pri", "thi_asa", "mer_bls", "tko_kwo", "sha", "dar")
# In the Korean table, this many items at the start of a type have the same name
KOREAN_SHARED_NAMES = {"OneHandSword": 81, "Bow": 12, "Katar": 10, "Book": 5}
ELEMENTS = ("ZeroWeak", "FireWeak", "WaterWeak", "WindWeak", "EarthWeak", "PoisonWeak", "HolyWeak", "DarkWeak",
            "PsychicWeak", "UndeadWeak")
STATS = ("Str", "Agi", "Vit", "Int", "Dex", "Luk")


def pack(types: str, *values) -> bytes:
    """Like struct.pack, but values that are missing are 0, and those that don't fit lose their upper bits.
    f is a fixed-point number with 12 bits for the fraction."""
    result = b""
    for kind, value in zip(types, values, strict=True):
        if kind == "f":
            value = value * 0x1000 + (0.5 if value > 0 else -0.5)
        size = {"b": 1, "h": 2, "i": 4, "f": 4}[kind]
        result += (int(value or 0) & (1 << size * 8) - 1).to_bytes(size, "little")
    return result


def align(data: bytes) -> bytes:
    return data + bytes(-len(data) % 4)


def pack_names(names: list[str]) -> tuple[list[int], bytes]:
    offsets = []
    data = b""
    for name in names:
        offsets.append(len(data))
        data += name.encode() + b"\0"
    return offsets, data


class TableBuilder:
    def __init__(self, source_dir: Path, padding_file: Path):
        self.source_dir = source_dir
        self.padding = json.loads(padding_file.read_text("utf-8"))

    @cache
    def load(self, name: str):
        from lupa import lua51

        lua = lua51.LuaRuntime(encoding="utf-8")
        lua.execute((self.source_dir / f"{name}.lua").read_text("utf-8"))
        return lua.globals()

    @staticmethod
    def rows(table) -> list:
        return [table[i] for i in range(1, len(table) + 1)] if table else []

    def padding_of(self, name: str, index: int, size: int) -> bytes:
        """The original tool did not clear its records, so bytes that no field uses contain what was in memory before"""
        # New records have no original contents
        return bytes.fromhex(self.padding[name])[index * size:(index + 1) * size].ljust(size, b"\0")

    def enemies(self, language: str) -> bytes:
        enemies = self.rows(self.load("enemy/enemylist").EnemyData)
        # The Korean tables only have placeholders. This one is Poring.
        offsets, names = pack_names([{"": e.Name, "_u": e.Name_u, "_h": "포린"}[language] for e in enemies])
        result = pack("i", len(enemies))
        for enemy, name in zip(enemies, offsets):
            drops = self.rows(enemy.DropTbl)
            abilities = self.rows(enemy.Ability)
            result += pack("bbhiiiiiii", 0, enemy.Lv, 0, enemy.Hp, enemy.Hp, 0, 0, enemy.BaseExp, enemy.JobExp, 0)
            result += pack("hhhhhh", 0, enemy.Int, enemy.Vit, enemy.Agi, enemy.Dex, enemy.Luc)
            result += pack("hhhhhhiii", enemy.MinAtk, 0, enemy.Def, enemy.MaxAtk, 0, enemy.Mdef, 0, 0, 0)
            result += pack("iii", enemy.Element, enemy.Type1, enemy.Type2)
            result += pack("hhh", enemy.SlashWeak, enemy.StrikeWeak, enemy.ThrustWeak)
            result += self.padding_of(f"enemylist{language}", 0, 2)
            result += pack("h" * 10, *(enemy[{"PoisonWeak": "PoisnWeak"}.get(key, key)] for key in ELEMENTS)) + bytes(20)
            result += pack("b" * 17, *(ability.SkillID for ability in abilities))
            result += pack("b" * 17, *(ability.Level for ability in abilities))
            result += pack("bbi", enemy.Aspd, enemy.ActType, name)
            result += pack("h" * 24, *(drop[key] for key in ("ItemType", "ItemID", "Per") for drop in drops))
            result += pack("iiiffff", enemy.WaitFrame, enemy.MoveFrame, enemy.Range, enemy.Speed, enemy.Height, enemy.Scale,
                           enemy.CursorH)
            result += pack("ifhhi", enemy.Size, enemy.AtkTiming, enemy.AtkSE, enemy.DeadSE, enemy.MoveSE)
        return align(result + names) + bytes(4)

    def skills(self, language: str) -> bytes:
        skills = self.rows(self.load("dat/skill").SkillTable)
        names = [{"": s.Name, "_u": s.Name_u, "_h": f"h{s.Name}"}[language] for s in skills]
        if language == "_h":
            names[182] = "노우 나사 어택"
            del names[183] # Shares the name before it
        offsets, name_data = pack_names(names)
        if language == "_h":
            offsets.insert(183, offsets[182])
        name_data = align(name_data)
        result = pack("i", len(name_data)) + name_data + pack("i", len(skills))
        for i, (skill, name) in enumerate(zip(skills, offsets)):
            result += pack("i", name)
            for level, info in enumerate(self.rows(skill.LevelInfo), 1):
                values = dict(info.items())
                # The Japanese and Korean tables have other values for two skills. Only the English one fits the script.
                if language != "_u" and i == 52 and level in (3, 4, 5):
                    values["TroubleRate"], values["ActionFrame"] = values["ActionFrame"], values["TroubleRate"]
                if language != "_u" and i == 118 and level == 8:
                    values["Damage"], values["MainRate"], values["SubRate"] = values["MainRate"], values["SubRate"], 0
                result += pack("hhhhhhhhhbbbbbb", *(values[key] for key in (
                    "ChargeRate", "ChargeDamage", "Damage", "MainRate", "SubRate", "CastFrame", "DelayFrame", "ValidFrame",
                    "TroubleFrame", "TroubleRate", "ActionFrame", "ChargeType", "NpcWait", "MaxHit", "Sp")))
            result += pack("bbbbhhhhhhbb", *(skill[key] for key in (
                "ActionType", "Type", "Group", "Element", "SkillEffect", "AttackEffect", "HitEffect", "StartSE", "HitSE",
                "AtariScale", "AtariID", "AtariValid")))
            result += pack("b" * 14, *(skill[f"BaseValue{key:02}"] for key in (*range(7), *range(10, 17))))
            result += pack("b", skill.TargetNum) + self.padding_of(f"skill{language}", i, 3)
            result += pack("ibbbb", skill.EquipProviso, skill.WaitFrame, skill.Interval, skill.TroubleType, skill.LevelMax)
        return result + bytes(4 * len(skills)) # The file has room for the vtable pointers, which are not in it

    def items(self, language: str) -> bytes:
        table = self.load("dat/item").ItemTable
        items = [(kind, item) for kind in ITEM_TYPES for item in self.rows(table[kind])]
        names = []
        offsets = []
        size = 0
        previous = None
        index = 0 # In the item type
        for i, (kind, item) in enumerate(items):
            name = {"": item.Name, "_u": item.Name_u, "_h": "일" if i else "이치무라"}[language]
            index += 1
            if i and items[i - 1][0] != kind:
                previous = None
                index = 0
            if language == "_h" and 0 < index < KOREAN_SHARED_NAMES.get(kind, 0):
                offsets.append(offsets[-1])
                previous = None
                continue
            if name == previous:
                offsets.append(offsets[-1])
                previous = None # The original tool only noticed every other repetition
                continue
            previous = name
            offsets.append(size)
            names.append(name)
            size += len(name.encode()) + 1
        name_data = align(pack_names(names)[1])

        result = pack("i", len(name_data)) + name_data + pack("i" * len(ITEM_TYPES), *(len(table[kind]) for kind in ITEM_TYPES))
        num_weapons = 0
        for (kind, item), name in zip(items, offsets):
            result += pack("ii", name, item.Price)
            if kind == "Consumption":
                result += pack("i", item.EffectType)
            elif kind == "Card":
                result += pack("hh", item.Special, item.SlotType)
            elif kind == "Arrow":
                result += pack("hbbi", item.Atk, item.Element, 0, item.Special)
            elif kind in WEAPON_TYPES:
                result += pack("ih", item.UseJob, item.Atk) + self.padding_of(f"item{language}", num_weapons, 1)
                num_weapons += 1
                result += pack("bbbbbb", *(item[key] for key in STATS))
                result += pack("bbbi", item.Slot, item.Element, item.Smelting, item.Special)
            elif kind not in ("Sundries", "Event"):
                result += pack("ihh", item.UseJob, item.Def, item.Mdef) + pack("bbbbbb", *(item[key] for key in STATS))
                result += pack("bbi", item.Slot, item.Smelting, item.Special)
        return result + bytes(4 * len(items)) # Vtable pointers, like for the skills

    def think(self, name: str) -> bytes:
        tables = self.rows(self.load(f"think/{name}").ThinkData)
        is_enemy = name == "enm_think"
        result = pack("i", len(tables))
        data = b""
        num_groups = 0
        for table in tables:
            rules, targets, actions, skills = (self.rows(table[key]) for key in ("UniTbl", "TarTbl", "ActTbl", "SkiTbl"))
            blocks = [
                b"".join(pack("bbbb", rule.Case, rule.Per, rule.Act, rule.SkiIdx) for rule in rules),
                b"".join(pack("bb", target.Tar, target.Per) for target in targets),
                b"".join(pack("bb", action.Act, action.Per) for action in actions),
                b"",
            ]
            for skill in skills:
                if is_enemy:
                    blocks[3] += pack("bb", skill.Ski, skill.Per) + self.padding_of(name, num_groups, 4)
                    num_groups += 1
                else:
                    blocks[3] += pack("bbbbbb", skill.Ski, *(skill[f"Per{i}"] for i in range(5)))
            offsets = []
            for block in blocks:
                offsets.append(4 + 20 * len(tables) + len(data))
                data += block
            counts = [len(rules), len(targets), len(actions), len(skills)]
            if is_enemy:
                counts = [counts[i] for i in (0, 2, 3, 1)]
                offsets = [offsets[i] for i in (1, 0, 2, 3)]
            result += pack("bbbb", *counts) + pack("iiii", *offsets)
        return result + data

    def recruit_growth(self) -> bytes:
        result = b""
        for group in self.rows(self.load("dat/fnpc").FnpcLvupTable):
            for unit in self.rows(group):
                result += pack("bbbbbb", *(unit[key] for key in ("Str", "Vit", "Agi", "Int", "Dex", "Luk")))
                for limit in self.rows(unit.Limit):
                    result += pack("bb", limit.Param, limit.Value)
                    result += b"".join(pack("bb", condition.Param, condition.Value) for condition in self.rows(limit.Condition))
        return result

    def skill_trees(self) -> bytes:
        result = b""
        for name in SKILL_TREES:
            skills = self.rows(self.load(f"skilltree/{name}").SkillTreeInfo)
            result += pack("h", len(skills))
            for skill in skills:
                result += pack("hhh", skill.SkillID, skill.Job, skill.MasteryNum)
                result += pack("h" * 10, *(skill[f"Mastery{key}{i}"] for i in range(5) for key in ("ID", "Level")))
                result += pack("h", skill.MasteryCondition)
        return result

    def parameters(self) -> bytes:
        param = self.load("chrparam/param")
        base_exp = self.rows(param.BaseExp.BaseExpTbl)
        job_exp = [self.rows(param.JobExp[f"JobExpTbl{key}"]) for key in "ABC"]
        units = self.rows(param.PlayerStatus)
        recruits = self.rows(param.FreeNPC)

        result = pack("bbbb", len(base_exp), *map(len, job_exp))
        result += b"".join(pack("i", level.Exp) for level in base_exp)
        result += align(b"".join(pack("b", level.Point) for level in base_exp))
        result += b"".join(pack("i", level.Exp) for table in job_exp for level in table)
        result += pack("ii", len(units), len(recruits))
        for unit in units:
            result += pack("bbbbiiiiii", 0, unit.BaseLV, unit.JobLV, 0, 200, 200, 200, 200, 0, 0) + pack("hbb", 48, 0, 0)
            result += pack("hhhhhh", *(unit[key] for key in ("Str", "Int", "Vit", "Agi", "Dex", "Luc"))) + bytes(24)
        for i, unit in enumerate(units):
            result += pack("i" * 10, i, unit.Job, unit.Head, unit.Color, 0xffff, 0xffff, 0xffff, 2, 0, 0)

        abilities = [self.rows(unit.Ability) for unit in units]
        lists = b""
        lists_offset = len(result) + 16 * len(units) + len(align(bytes(len(units)))) + 4 * len(units)
        for table in abilities:
            for key in ("SkillID", "Level", "Count"):
                result += pack("i", lists_offset + len(lists))
                lists += align(b"".join(pack("b", ability[key]) for ability in table))
            result += pack("i", len(table))
        result += align(b"".join(pack("b", unit.Person) for unit in units))
        result += b"".join(pack("i", unit.Type) for unit in units) + lists

        for unit in recruits:
            result += pack("i" * 10, 21, unit.Job, unit.Head, unit.Color, 0xffff, 0xffff, unit.Acce, 2, 3, 0)
        for job in self.rows(param.JobCalcData):
            result += pack("fff", job.HpRate, job.HpCoeff, job.SpCoeff)
            result += pack("f" * 13, *(job.Aspd[key] for key in ("Hand", "Knife", "OHSwd", "THSwd", "OHSpr", "THSpr", "OHAxe",
                                                                "THAxe", "Club", "Rod", "Bow", "Katar", "Book")))
        trust = self.rows(param.Trust.Level)
        result += b"".join(pack("h", level[key]) for key in ("Param", "Per") for level in trust)
        result += b"".join(pack("h", change.Param) for change in self.rows(param.Trust.Value))
        result += b"".join(pack("h", level.Limit) for level in self.rows(param.Limit.JobLvMax))
        result += b"".join(pack("i", bonus.Value) for bonus in self.rows(param.Limit.Bonus))
        for key in ("Level1", "Level2", "Level3"):
            result += b"".join(pack("h", level.Value) for level in self.rows(param.Fame[key]))
        condition = param.Condition
        for i, key in enumerate(("WeakImmortal", "WeakFreeze", "WeakStone")):
            rates = condition[key]
            result += pack("hhh", rates.SlashWeak, rates.StrikeWeak, rates.ThurstWeak) + self.padding_of("param", i, 2)
            result += pack("h" * 10, *(rates[element] for element in ELEMENTS))
        result += pack("i" * 12, *(condition[key] for key in (
            "PoisonDamageFrame", "PoisonDamageRate", "PoisonDamageHpLine", "PoisonDefDown", "BlindHitDown", "BlindFleeDown",
            "CurseSpeedRate", "StoneMdefUp", "StoneDefDown", "FreezeMdefUp", "FreezeDefDown", "SleepCriticalRate")))
        distance = param.Distance
        result += pack("ffff", distance.NearWepDist, distance.ThrustWepDist, distance.BowWepDist, distance.MagicDist)
        result += pack("f" * 7, *(distance.ReviseDist[f"{key}Dist"] for key in ("Brave", "Temper", "Cool", "Timid", "Clever",
                                                                              "Loner", "Fellow")))
        return result

    def build(self) -> dict[str, bytes]:
        tables = {}
        for language in LANGUAGES:
            tables[f"enemylist{language}"] = self.enemies(language)
            tables[f"item{language}"] = self.items(language)
            tables[f"skill{language}"] = self.skills(language)
        for name in (*(f"chr_think{i:02}" for i in range(1, 10)), "enm_think"):
            tables[name] = self.think(name)
        tables["fnpc"] = self.recruit_growth()
        tables["param"] = self.parameters()
        tables["skilltree"] = self.skill_trees()
        return tables
