Fadeout(true, true, 0, 60)
WaitFade()
PlayBgm(3)
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1007-1019
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1023-1045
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

  local function TurnToUnit(unit, target) -- lines 1047-1077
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

  local1.camera = GetCameraDist()
  local local5, local6, local7
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.BOSS = LoadUnit(19, 68)
  SetUnitPos(0, 0, 0.0078, 0)
  SetUnitPos(local1.RUCIFY, -0.5, 0.0078, 0)
  SetUnitPos(local1.LICIRU, -0.15, 0.0078, 0.5)
  SetUnitPos(local1.BOSS, 0.3, 0.0078, -0.3)
  SetUnitOffset(local1.BOSS, 0, 0.85, 0)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 0)
  SetEventMoveSpeedRate(local1.LICIRU, 0.3)
  SetUnitScriptFile(local1.BOSS, "/script/sub01/sub_0031b.lbn")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  local5, local6, local7 = GetUnitPos(local1.LICIRU)
  SetCameraPos(local5, local6, local7 + -0.25)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  LoadMesData("s0031.msg")
  SetContinueTown(3)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  MoveCamera(30, -0.15, 0, 0, true)
  MoveUnit(local1.LICIRU, -0.3, 0, 0, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(1)
  MoveCamera(30, 0.15, 0, 0, true)
  MoveUnit(local1.LICIRU, 0.3, 0, 0, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.3)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.3)
  local5, local6, local7 = GetMidpoint(local1.LICIRU, 0)
  MoveCamera(30, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2.5)
  JumpUnit(local1.LICIRU, 0.3)
  SetMes(2)
  WaitTime(0.5)
  TurnToUnit(0, local1.LICIRU)
  WaitTime(1)
  SetMes(3)
  WaitTime(1)
  StartAutoEmotion(local1.LICIRU, 36, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.3)
  MoveUnit(local1.RUCIFY, 0.15, 0, 0, true)
  WaitMoveUnit(local1.RUCIFY)
  local5, local6, local7 = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(30, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(5)
  WaitTime(1)
  PlaySe(543)
  ShakeCamera(30, 0.3)
  WaitShakeCamera()
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  PlaySe(543)
  ShakeCamera(30, 0.3)
  WaitShakeCamera()
  PlaySe(73)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  WaitTime(1)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitOffset(local1.BOSS)
  local1.x, local1.dummy, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  PlaySe(73)
  local1.cnt = 180
  SetBgmVolume(0, 120)
  while local1.cnt > 0 do
    local1.y = local1.y - 0.005
    if local1.cnt == 120 then
      local1.efe = CreateEffect(local1.x, 0.1, local1.z, 2, 88, true, 2)
      PlaySe(411)
    end
    if local1.cnt == 70 then
      PlaySe(411)
    end
    SetUnitOffset(local1.BOSS, 0, local1.y, 0)
    SetCameraPos(local1.x, local1.y, local1.z + -0.25)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
    if local1.cnt == 20 then
      PlaySe(411)
    end
  end
  WaitFrame(30)
  PlaySe(411)
  WaitFrame(15)
  DeleteEffect(local1.cnt)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(0)
  MoveCamera(20, local5, local6, local7)
  WaitMoveCamera()
  PlayBgm(27)
  SetFieldBgmNo(27)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(0.2)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitFrame(10)
  PlaySe(73)
  WaitTime(0.5)
  CreateEffect(-0.25, 0.0078, -0.2, 2, 56)
  WaitFrame(10)
  PlaySe(135)
  CreateEffect(0.15, 0.0078, 0.25, 2, 56)
  WaitFrame(10)
  PlaySe(135)
  CreateEffect(0.45, 0.0078, 0.4, 2, 56)
  WaitFrame(10)
  PlaySe(135)
  WaitTime(1)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ClearTalkInfo()
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
