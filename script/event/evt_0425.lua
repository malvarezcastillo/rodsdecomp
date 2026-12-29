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
  WaitTime(0.5)
  local1.dir = GetUnitDir(0)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(0, local1.x, local1.y, local1.z)
  WaitMoveUnit(0)
  SetUnitDir(0, local1.dir)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0425.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.HEROINE = LoadUnit(1, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitPos(0, -0.2, 0.2373, 0.1)
  SetUnitPos(local1.HEROINE, -0.5, 0.2373, 0.25)
  SetUnitPos(local1.RUCIFY, -0.35, 0.2373, -0.2)
  SetUnitPos(local1.OUGONTYUU, 0.3, 0.2373, -0.1)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(0, 0.0078, -0.5)
  Fadein(true, false, 60)
  WaitTime(2)
  StartAutoEmotion(0, 23, 1)
  PlaySe(53)
  WaitTime(1.5)
  StartAutoEmotion(local1.OUGONTYUU, 5, 1, 50)
  PlaySe(55)
  WaitTime(1)
  JumpUnit(local1.OUGONTYUU, 0.5)
  JumpUnit(local1.OUGONTYUU, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23)
  PlaySe(514)
  WaitTime(0.5)
  SpinUnit(local1.OUGONTYUU)
  local1.se = PlaySe(131)
  local1.fw1 = CreateEffect(0.25, 0.2373, 0.3, 2, 2)
  local1.fw2 = CreateEffect(0.15, 0.2373, 0, 2, 2)
  local1.fw3 = CreateEffect(0.05, 0.2373, -0.3, 2, 2)
  WaitTime(0.5)
  DeleteEffect(local1.magicA)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.OUGONTYUU, 15, 3, 50)
  MoveUnit(local1.OUGONTYUU, 1, 0, 0.1, true)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  WaitTime(2)
  MoveUnit(local1.RUCIFY, 0.35, 0, 0, true)
  MoveCamera(30, 0.1, 0, 0, true)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitMotion(local1.RUCIFY, 3)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.MB = CreateEffect(local1.x + 0.2, local1.y, local1.z, 2, 35)
  PlaySe(105)
  WaitTime(0.3)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  DeleteEffect(local1.fw1)
  DeleteEffect(local1.fw2)
  DeleteEffect(local1.fw3)
  StopSe(local1.se)
  SetBgmVolume(0, 120)
  WaitTime(1)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  PlayBgm(4)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(1)
  MoveUnit(0, 1, 0, 0, true)
  MoveUnit(local1.RUCIFY, 1, 0, 0, true)
  MoveUnit(local1.HEROINE, 1, 0, 0, true)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.OUGONTYUU)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  PlacePartyNearHero()
  SetFieldBgmNo(4)
  OnGameFlag(328)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4007)
end
