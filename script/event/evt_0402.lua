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

  local function SpinUnit(unit) -- lines 1073-1113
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

  local function TurnToUnit(unit, target) -- lines 1115-1145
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
  WaitFrame(30)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.OUGONTYUU = LoadUnit(19, 71)
  local1.MUSI1 = LoadUnit(19, 10)
  local1.MUSI2 = LoadUnit(19, 10)
  local1.MUSI3 = LoadUnit(19, 10)
  local1.MUSI4 = LoadUnit(19, 10)
  local1.UHERO = LoadUnit(0, 32)
  local1.HEROINE = LoadUnit(1, 32)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(local1.OUGONTYUU, -1.2, 0.0078, -1.1)
  SetUnitDir(local1.OUGONTYUU, 3)
  SetUnitDir(local1.MUSI1, 1)
  SetUnitDir(local1.MUSI2, 0)
  SetUnitDir(local1.MUSI3, 3)
  SetUnitDir(local1.MUSI4, 2)
  SetUnitScriptFile(local1.OUGONTYUU, "/script/event/evt_0403.lbn")
  OnGameFlag(4015)
  LoadMesData("d0402.msg")
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.x = local1.x - 1
  local1.z = local1.z - 1
  local1.emoH = 50
  EventCameraMode()
  SetCameraPos(local1.x - 0.18, local1.y, local1.z - 0.18 + -0.25 - 0.25)
  Fadein(true, false, 120)
  MoveCamera(1, local1.x - 0.2, local1.y, local1.z - 0.2 + -0.25)
  MoveUnit(local1.OUGONTYUU, -1.2, 0, -1.2, true)
  WaitMoveUnit(local1.OUGONTYUU)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.OUGONTYUU, 10, 1.5, local1.emoH)
  PlaySe(55)
  ChangeCameraDist(100, 60)
  WaitTime(2)
  SpinUnit(local1.OUGONTYUU)
  SetUnitMotion(local1.OUGONTYUU, 3)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.efe = CreateEffect(local1.x + 0.2, local1.y, local1.z + 0.2, 2, 170)
  local1.efe = CreateEffect(local1.x + 0.2, local1.y, local1.z - 0.2, 2, 170)
  local1.efe = CreateEffect(local1.x - 0.2, local1.y, local1.z + 0.2, 2, 170)
  local1.efe = CreateEffect(local1.x - 0.2, local1.y, local1.z - 0.2, 2, 170)
  WaitTime(0.7)
  CreateEffect(local1.x, local1.y, local1.z, 2, 88, false, 2)
  PlaySe(212)
  local1.efe = CreateEffect(local1.x + 0.2, local1.y - 0.1, local1.z + 0.2, 2, 114)
  local1.efe = CreateEffect(local1.x + 0.2, local1.y - 0.1, local1.z - 0.2, 2, 114)
  local1.efe = CreateEffect(local1.x - 0.2, local1.y - 0.1, local1.z + 0.2, 2, 114)
  local1.efe = CreateEffect(local1.x - 0.2, local1.y - 0.1, local1.z - 0.2, 2, 114)
  SetUnitPos(local1.MUSI1, local1.x - 0.2, local1.y, local1.z - 0.2)
  SetUnitPos(local1.MUSI2, local1.x + 0.2, local1.y, local1.z - 0.2)
  SetUnitPos(local1.MUSI3, local1.x + 0.2, local1.y, local1.z + 0.2)
  SetUnitPos(local1.MUSI4, local1.x - 0.2, local1.y, local1.z + 0.2)
  WaitTime(2)
  StartAutoEmotion(local1.OUGONTYUU, 22, 3.3, local1.emoH)
  WaitTime(0.8)
  SetUnitDir(local1.OUGONTYUU, 2)
  WaitTime(0.8)
  SetUnitDir(local1.OUGONTYUU, 1)
  WaitTime(0.8)
  SetUnitDir(local1.OUGONTYUU, 0)
  WaitTime(2.4)
  StartAutoEmotion(local1.OUGONTYUU, 8, 1, local1.emoH)
  PlaySe(41)
  WaitTime(2)
  SetUnitDir(local1.MUSI1, 3)
  SetUnitDir(local1.MUSI2, 2)
  SetUnitDir(local1.MUSI3, 1)
  SetUnitDir(local1.MUSI4, 0)
  WaitTime(1)
  StartAutoEmotion(local1.MUSI1, 23, 1, local1.emoH)
  StartAutoEmotion(local1.MUSI2, 23, 1, local1.emoH)
  StartAutoEmotion(local1.MUSI3, 23, 1, local1.emoH)
  StartAutoEmotion(local1.MUSI4, 23, 1, local1.emoH)
  PlaySe(53)
  WaitTime(1.5)
  MoveUnit(local1.MUSI1, -0.8, local1.y, -0.8, true)
  MoveUnit(local1.MUSI2, 1, local1.y, -1, true)
  MoveUnit(local1.MUSI3, 1, local1.y, 1, true)
  MoveUnit(local1.MUSI4, -1, local1.y, 1, true)
  WaitTime(2.5)
  StartAutoEmotion(local1.OUGONTYUU, 25, 1, local1.emoH)
  PlaySe(55)
  WaitTime(2)
  UnloadUnit(local1.MUSI1)
  UnloadUnit(local1.MUSI2)
  UnloadUnit(local1.MUSI3)
  UnloadUnit(local1.MUSI4)
  SetUnitPos(local1.UHERO, -0.7, 0.0078, -2.5)
  SetUnitPos(local1.HEROINE, -0.35, 0.0078, -2.7)
  SetUnitPos(local1.RUCIFY, -0.52, 0.0078, -2.9)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UHERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(local1.UHERO, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  MoveCamera(60, local1.x + 0.2, local1.y, local1.z + -0.25 - 0.1)
  ChangeCameraDist(130, 60)
  WaitMoveCamera()
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.UHERO, 23)
  PlaySe(53)
  WaitTime(0.5)
  TurnToUnit(local1.UHERO, local1.RUCIFY)
  WaitTime(0.5)
  EndEmotion(local1.UHERO)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(local1.RUCIFY, -0.1, 0, 0.1, true)
  WaitMoveUnit(local1.RUCIFY)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UHERO, local1.RUCIFY)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HEROINE)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.UHERO)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  TurnToUnit(local1.UHERO, local1.OUGONTYUU)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(7)
  StartEmotion(local1.UHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UHERO)
  WaitTime(0.5)
  SetMesAsync(8)
  WaitTime(0.5)
  CharCameraMode(local1.UHERO)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveUnit(local1.UHERO, local1.x + 0.15, local1.y, local1.z - 0.1)
  SetBgmVolume(0, 120)
  WaitTime(1)
  ClearMes()
  WaitMoveUnit(local1.UHERO)
  SetUnitMotion(local1.UHERO, 4)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitFrame(10)
  PlaySe(26)
  SetUnitMotion(local1.OUGONTYUU, 7)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.02
    local1.z = local1.z + 0.01
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UHERO, 2)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitTime(0.5)
  TurnToUnit(local1.OUGONTYUU, local1.UHERO)
  WaitTime(1)
  PlayBgm(27)
  local1.x, local1.y, local1.z = GetMidpoint(local1.RUCIFY, local1.HEROINE)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -0.1, 0, 0.2, true)
  MoveCamera(30, -0.05, 0, 0.1, true)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HEROINE)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.UHERO)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UHERO, local1.OUGONTYUU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.UHERO, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  StartAutoEmotion(local1.OUGONTYUU, 7, 1, local1.emoH)
  PlaySe(55)
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveUnit(local1.UHERO, local1.x + 0.15, local1.y, local1.z - 0.1)
  WaitMoveUnit(local1.UHERO)
  SetUnitMotion(local1.UHERO, 4)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitFrame(10)
  PlaySe(26)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.05, 0, 0.025, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.01
    local1.z = local1.z + 0.005
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UHERO, 2)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitTime(1)
  SetUnitMotion(local1.OUGONTYUU, 3)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(20, 0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.03
    local1.z = local1.z - 0.015
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  PlaySe(68)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.015
    local1.z = local1.z - 0.01
    SetUnitPos(local1.UHERO, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  TurnToUnit(local1.UHERO, local1.OUGONTYUU)
  WaitTime(1)
  SetUnitMotion(local1.UHERO, 4)
  SetUnitFixMotionFlag(local1.UHERO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.01
    local1.z = local1.z + 0.01
    SetUnitPos(local1.UHERO, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  PlaySe(17)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  SetUnitPos(local1.OUGONTYUU, local1.x - 10.15, local1.y, local1.z - 0.1)
  CreateEffect(local1.x, local1.y - 0.1, local1.z, 2, 112)
  PlaySe(104)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  WaitTime(0.25)
  SetUnitMotion(local1.UHERO, 2)
  SetUnitFixMotionFlag(local1.UHERO, false)
  StartAutoEmotion(local1.UHERO, 0, 1)
  PlaySe(41)
  WaitTime(1.5)
  SetUnitDir(local1.UHERO, 0)
  WaitTime(0.6)
  SetUnitDir(local1.UHERO, 1)
  StartAutoEmotion(local1.UHERO, 1, 1)
  PlaySe(54)
  WaitTime(1)
  TurnToUnit(local1.OUGONTYUU, local1.UHERO)
  SetUnitPos(local1.OUGONTYUU, local1.x - 0.25, local1.y, local1.z - 0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 113)
  WaitTime(1)
  SetUnitMotion(local1.OUGONTYUU, 3)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y + 0.05, local1.z + 0.05, 2, 8)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  CreateEffect(local1.x + 0.3, local1.y, local1.z, 2, 123)
  PlaySe(243)
  WaitFrame(10)
  SetUnitMotion(local1.UHERO, 7)
  SetUnitFixMotionFlag(local1.UHERO, false)
  MoveCamera(20, 0.225, 0, 0.15, true)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.UHERO)
  local1.cnt = 15
  while local1.cnt > 0 do
    local1.xx = local1.xx + 0.03
    local1.zz = local1.zz + 0.02
    SetUnitPos(local1.UHERO, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.UHERO, 8)
  SetUnitFixMotionFlag(local1.UHERO, false)
  ClearTalkInfo()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UHERO, 60, -250)
  WaitTime(0.25)
  SetMes(16)
  WaitTime(0.5)
  ClearTalkInfo()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UHERO, 90)
  SetUnitMotion(local1.UHERO, 9)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  ClearTalkInfo()
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UHERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitMotion(local1.UHERO, 1)
  SetUnitFixMotionFlag(local1.UHERO, false)
  SetMes(19)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  MoveUnit(local1.OUGONTYUU, local1.x - 0.25, local1.y, local1.z - 0.2)
  WaitTime(0.5)
  TurnToUnit(local1.UHERO, local1.OUGONTYUU)
  WaitTime(0.5)
  StartAutoEmotion(local1.UHERO, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetUnitMotion(local1.OUGONTYUU, 3)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  WaitFrame(10)
  Fadeout(true, false, 1, 5)
  WaitFade()
  SetUnitPos(local1.UHERO, local1.x + 0.1, local1.y, local1.z + 0.1)
  SetUnitPos(local1.RUCIFY, local1.x - 0.05, local1.y, local1.z - 0.1)
  TurnToUnit(local1.RUCIFY, local1.OUGONTYUU)
  WaitTime(0.25)
  PlaySe(66)
  WaitTime(0.25)
  Fadein(true, false, 5)
  WaitFade()
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  SetEventMoveSpeedRate(local1.HEROINE, 2)
  MoveUnit(local1.HEROINE, local1.x + 0.3, local1.y, local1.z - 0.4)
  WaitMoveUnit(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  local1.magicA = CreateEffect(local1.x, local1.y + 0.01, local1.z, 2, 23)
  PlaySe(514)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  WaitUnitMotion(local1.HEROINE)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  DeleteEffect(local1.magicA)
  PlaySe(409)
  CreateEffect(local1.x, local1.y, local1.z, 2, 172)
  WaitFrame(20)
  PlaySe(30)
  CreateEffect(local1.x, local1.y, local1.z, 2, 171)
  SetUnitMotion(local1.OUGONTYUU, 7)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.02
    local1.z = local1.z + 0.01
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.efe = CreateEffect(local1.x, local1.y, local1.z, 2, 172)
  WaitFrame(10)
  local1.efe2 = CreateEffect(local1.x, local1.y, local1.z, 2, 172)
  WaitFrame(10)
  PlaySe(30)
  local1.efe3 = CreateEffect(local1.x, local1.y, local1.z, 2, 171)
  WaitFrame(10)
  PlaySe(30)
  local1.efe4 = CreateEffect(local1.x, local1.y, local1.z, 2, 171)
  SetUnitMotion(local1.OUGONTYUU, 7)
  SetUnitFixMotionFlag(local1.OUGONTYUU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  MoveCamera(20, -0.1, 0, 0.05, true)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.03
    local1.z = local1.z + 0.01
    SetUnitPos(local1.OUGONTYUU, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  local1.efe5 = CreateEffect(local1.x, local1.y, local1.z, 2, 30)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UHERO, local1.HEROINE)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  TurnToUnit(local1.UHERO, local1.HEROINE)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.UHERO)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.RUCIFY)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.xx = local1.xx + 0.01
    local1.zz = local1.zz + 0.01
    SetUnitPos(local1.RUCIFY, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  PlaySe(30)
  ShakeCamera(5, 0.1)
  SetUnitMotion(local1.UHERO, 7)
  SetUnitFixMotionFlag(local1.UHERO, false)
  TurnToUnit(local1.UHERO, local1.RUCIFY)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.UHERO)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.xx = local1.xx + 0.02
    local1.zz = local1.zz + 0.01
    SetUnitPos(local1.UHERO, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(0.25)
  StartAutoEmotion(local1.UHERO, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.UHERO, local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.OUGONTYUU)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetUnitMotion(local1.UHERO, 2)
  SetUnitFixMotionFlag(local1.UHERO, false)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  DeleteEffect(local1.efe5)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UHERO)
  UnloadUnit(local1.UHERO)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  PlacePartyNearHero()
  SetFieldBgmNo(27)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
