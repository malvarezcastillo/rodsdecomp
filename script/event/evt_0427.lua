do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1073-1095
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function SpinUnit(unit) -- lines 1097-1137
    local1.dir = GetUnitDir(unit)
    local1.dir2 = local1.dir + 1
    local1.dir3 = local1.dir2 + 1
    local1.dir4 = local1.dir3 + 1
    if local1.dir4 > 3 then
      local1.dir4 = local1.dir4 - 4
    end
    if local1.dir3 > 3 then
      local1.dir3 = local1.dir3 - 4
    end
    if local1.dir2 > 3 then
      local1.dir2 = local1.dir2 - 4
    end
    SetUnitDir(unit, local1.dir4)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir3)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir2)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir)
  end

  local function TurnToUnit(unit, target) -- lines 1139-1169
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  Fadeout(true, true, 0, 60)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  ChangeMap(19, 0, 0)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0427.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.HEROINE = LoadUnit(1, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.OUGONTYUU, 3)
  SetUnitPos(0, -7.9, 0, 5.8)
  SetUnitPos(local1.RUCIFY, -8.3, 0, 5.3)
  SetUnitPos(local1.HEROINE, -7.7, 0, 5.1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitPos(local1.OUGONTYUU, -8.05, 0, 5.4)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(-8, 0.0078, 5.2)
  Fadein(true, false, 120)
  WaitFade()
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.OUGONTYUU, 5, 1, 50)
  PlaySe(41)
  WaitTime(0.5)
  TurnToUnit(local1.OUGONTYUU, local1.HEROINE)
  WaitTime(0.5)
  TurnToUnit(local1.OUGONTYUU, 0)
  WaitTime(0.5)
  TurnToUnit(local1.OUGONTYUU, local1.RUCIFY)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23)
  WaitTime(0.25)
  JumpUnit(local1.OUGONTYUU, 0.5)
  DeleteEffect(local1.magicA)
  CreateEffect(local1.x, local1.y, local1.z, 2, 97)
  PlaySe(182)
  WaitTime(1)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitMotion(local1.RUCIFY, 3)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  MoveCamera(20, 0.2, 0, 0.1, true)
  local1.frm = 10
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.RUCIFY)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.RUCIFY)
  local1.x01 = local1.x01 + 0.2
  local1.z01 = local1.z01 + 0.1
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.RUCIFY, local1.x0, local1.y00, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  PlaySe(17)
  local1.frm = 5
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.OUGONTYUU)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.OUGONTYUU)
  local1.x01 = local1.x01 + 0.2
  local1.z01 = local1.z01 + 0.1
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.OUGONTYUU, local1.x0, local1.y00, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitFrame(10)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  MoveCamera(120, 0, 0, 2, true)
  SetEventMoveSpeedRate(local1.OUGONTYUU, 3)
  MoveUnit(local1.OUGONTYUU, -0.3, 0, 0.3, true)
  WaitMoveUnit(local1.OUGONTYUU)
  SetUnitDir(0, 0)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  MoveUnit(local1.OUGONTYUU, 0.1, 0, 1.5, true)
  WaitMoveUnit(local1.OUGONTYUU)
  SetUnitPos(local1.OUGONTYUU, 0, 0, 0)
  WaitTime(1)
  SetMes(0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  MoveCamera(60, -8, 0.0078, 5.2)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.5)
  TurnToUnit(0, local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  UnloadUnit(local1.HEROINE)
  local1.HEROINE = LoadUnit(20, 66)
  SetUnitPos(local1.HEROINE, local1.x, local1.y, local1.z)
  SetUnitMotion(local1.HEROINE, 14)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.OUGONTYUU)
  WaitTime(1)
  ChangeMap(18, 2, 0)
  local1.NPCA = LoadUnit(20, 48)
  local1.NPCB = LoadUnit(20, 48)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetUnitPos(local1.NPCA, 3.85, 0, -9.1)
  SetUnitPos(local1.NPCB, 4.26, 0, -8.8)
  SetUnitPos(local1.OUGONTYUU, 3, 0, -8.8)
  SetUnitAlpha(local1.OUGONTYUU, 0, 0)
  SetUnitDir(local1.OUGONTYUU, 1)
  ChangeCameraDist(130)
  local1.x, local1.y, local1.z = GetMidpoint(local1.NPCA, local1.NPCB)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  Fadein(true, false, 120)
  WaitFade()
  RegistTalkInfoL("兵士Ａ", "Soldier A　", "Soldier A　", local1.NPCA)
  RegistTalkInfoL("兵士Ｂ", "Soldier B　", "Soldier B　", local1.NPCB)
  StartAutoEmotion(local1.NPCA, 36, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  TurnToUnit(local1.NPCA, local1.NPCB)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  TurnToUnit(local1.NPCB, local1.NPCA)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPCB)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SpinUnit(local1.NPCB)
  WaitTime(0.2)
  StartAutoEmotion(local1.NPCB, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.NPCB, local1.NPCA)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPCB, 0, 1)
  PlaySe(41)
  JumpUnit(local1.NPCB, 0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitAlpha(local1.OUGONTYUU, 1, 1)
  WaitTime(1)
  MoveUnit(local1.OUGONTYUU, 0.55, 0, 0.05, true)
  MoveCamera(30, 0.5, 0, 0.1, true)
  WaitMoveUnit(local1.OUGONTYUU)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.OUGONTYUU, local1.NPCB)
  MoveCamera(15, local1.x, local1.y, local1.z + -0.25 - 0.1)
  WaitMoveCamera()
  WaitTime(0.25)
  TurnToUnit(local1.NPCB, local1.OUGONTYUU)
  WaitTime(0.25)
  StartAutoEmotion(local1.NPCB, 0, 1)
  PlaySe(41)
  WaitTime(0.25)
  SetMes(11)
  WaitTime(0.25)
  StartAutoEmotion(local1.NPCB, 15, 1)
  WaitTime(0.25)
  SetMes(12)
  WaitTime(0.5)
  TurnToUnit(local1.NPCA, local1.OUGONTYUU)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPCA, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  local1.frm = 20
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.NPCA)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.NPCA)
  local1.x01 = local1.x01 + 0.1
  while local1.frm > 0 do
    local1.r = (20 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.NPCA, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.25)
  TurnToUnit(local1.OUGONTYUU, local1.NPCA)
  WaitTime(0.25)
  local1.frm = 20
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local1.NPCA)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local1.NPCA)
  local1.x01 = local1.x01 + 0.1
  while local1.frm > 0 do
    local1.r = (20 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local1.NPCA, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetMes(14)
  WaitTime(0.25)
  SetEventMoveSpeedRate(local1.NPCB, 2)
  MoveUnit(local1.NPCB, 2, 0, 0.3, true)
  WaitTime(0.5)
  SetUnitDir(local1.NPCA, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPCA, 0, 1)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  TurnToUnit(local1.NPCA, local1.OUGONTYUU)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPCA, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetUnitDir(local1.NPCA, 1)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.NPCA, 2)
  WaitTime(0.5)
  MoveUnit(local1.NPCA, 2, 0, 0.3, true)
  WaitTime(1.5)
  MoveUnit(local1.OUGONTYUU, 0.3, 0, -0.1, true)
  WaitMoveUnit(local1.OUGONTYUU)
  SetUnitDir(local1.OUGONTYUU, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.OUGONTYUU, 5, 1, 50)
  PlaySe(55)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  ChangeMap(19, 0, 0)
  SetUnitPos(0, -7.9, 0, 5.8)
  SetUnitDir(0, 1)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  SetFieldBgmNo(4)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  PlacePartyNearHero()
  OnGameFlag(329)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4004)
  OffGameFlag(4007)
end
