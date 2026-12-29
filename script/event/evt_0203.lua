Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 1017-1079
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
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

  local function MoveCameraToUnit(unit, duration) -- lines 1089-1093
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1097-1109
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1113-1119
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1123-1161
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  local1.bx, local1.by, local1.bz = 0
  local1.BOXx, local1.BOXy, local1.BOXz = 0
  LoadMesData("d0203.msg")
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  PartyOut(1)
  PartyOut(2)
  local1.boss = LoadUnit(19, 77)
  SetUnitPos(local1.boss, 7.7822, 0.0078, -14)
  SetUnitDir(local1.boss, 0)
  SetUnitScriptFile(local1.boss, "/script/event/evt_0204.lbn")
  local1.BOX = LoadUnit(20, 58)
  SetUnitPos(local1.BOX, 2.2, 0.0078, -0.6)
  SetUnitDir(local1.BOX, 2)
  local1.BOXx, local1.BOXy, local1.BOXz = GetUnitPos(local1.BOX)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitPos(local1.RUCIFY, 3.2, 0.0078, -5.3)
  SetUnitDir(local1.RUCIFY, 0)
  local1.HEROINE = LoadUnit(1, 19)
  SetUnitPos(local1.HEROINE, 3.35, 0.0078, -4.7)
  if GetJob(0) == 0 then
    OnGameFlag(2084)
  elseif GetJob(0) == 1 then
    OnGameFlag(2085)
  elseif GetJob(0) == 2 then
    OnGameFlag(2086)
  elseif GetJob(0) == 3 then
    OnGameFlag(2087)
  elseif GetJob(0) == 4 then
    OnGameFlag(2088)
  elseif GetJob(0) == 5 then
    OnGameFlag(2089)
  elseif GetJob(0) == 6 then
    OnGameFlag(2090)
  elseif GetJob(0) == 7 then
    OnGameFlag(2091)
  elseif GetJob(0) == 8 then
    OnGameFlag(2092)
  elseif GetJob(0) == 9 then
    OnGameFlag(2093)
  elseif GetJob(0) == 10 then
    OnGameFlag(2094)
  elseif GetJob(0) == 11 then
    OnGameFlag(2095)
  elseif GetJob(0) == 12 then
    OnGameFlag(2096)
  elseif GetJob(0) == 13 then
    OnGameFlag(2097)
  elseif GetJob(0) == 14 then
    OnGameFlag(2098)
  end
  if GetJob(local1.RUCIFY) == 1 then
    OnGameFlag(2099)
  end
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  EventCameraMode()
  SetCameraPos(3.1, 0.0078, -4)
  SetUnitPos(0, 3.05, 0.0078, -4.5)
  Fadein(true, false, 60)
  MoveCamera(60, 3.1, 0.0078, -3.5)
  SetEventMoveSpeedRate(0, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.7)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  MoveUnit(0, -0.2, 0, 1.5, true)
  MoveUnit(local1.HEROINE, 0.1, 0, 1.5, true)
  MoveUnit(local1.RUCIFY, -0.1, 0, 1.5, true)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.4)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.2)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(0.2)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(40, 2.85, 0.0078, -3.2)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 0.7, 96, true)
  MoveUnitBy(0, -0.05, 0.2, 10)
  WaitTime(1)
  MoveCamera(60, local1.BOXx, local1.BOXy, local1.BOXz - 0.2)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  CreateEffect(local1.BOXx + 0.08, local1.BOXy + 0.1, local1.BOXz, 2, 235)
  PlaySe(62)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.HEROINE, 20)
  SetUnitDir(local1.HEROINE, 0)
  StartAutoEmotion(local1.HEROINE, 0, 1, 96, true)
  WaitTime(1.2)
  MoveUnit(local1.HEROINE, -0.11, 0, 0.11, true)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(0.2)
  SetMes(2)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1)
  SetEventMoveSpeedRate(local1.HEROINE, 0.9)
  MoveUnit(0, local1.BOXx + 0.1, local1.BOXy, local1.BOXz - 0.2)
  MoveUnit(local1.HEROINE, local1.BOXx, local1.BOXy, local1.BOXz - 0.4)
  WaitTime(2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.z = local1.z - 0.2
  ChangeCameraDist(110, 100)
  MoveCamera(100, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 10)
  WaitTime(1.5)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitPos(local1.HEROINE, local1.BOXx - 0.15, local1.BOXy, local1.BOXz - 0.3)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitMotion(local1.HEROINE, 9)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  ChangeCameraDist(120, 60)
  MoveCamera(60, local1.BOXx, local1.BOXy, local1.BOXz - 0.3)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(44)
  SetUnitMotion(local1.BOX, 14)
  CreateEffect(local1.BOXx, 0.1, local1.BOXz, 2, 246)
  WaitTime(0.8)
  SetUnitAlpha(local1.BOX, 0, 0.5)
  PlaySe(4, 127)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.5)
  UnloadUnit(local1.BOX)
  MoveCamera(10, 0, 0, -0.2, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitDir(0, 7)
  StartEmotion(0, 22)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2, 70)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.z = local1.z - 0.2
  MoveCamera(15, local1.x, local1.y, local1.z - 0.1)
  MoveUnit(0, 0.11, 0, -0.11, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitDir(local1.HEROINE, 2)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.z = local1.z - 0.2
  MoveCamera(40, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  CharCameraMode(local1.RUCIFY)
  WaitTime(0.2)
  SetUnitDir(local1.RUCIFY, 0)
  StartEmotion(local1.RUCIFY, 0, 96, true)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.7)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(local1.RUCIFY, local1.x + 0.6, local1.y, local1.z - 2.1)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  WaitMoveUnit(local1.RUCIFY)
  SetCameraToUnit(local1.RUCIFY)
  MoveCameraBetween(local1.HEROINE, 0, 20)
  WaitMoveCamera()
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.HEROINE, 0)
  WaitTime(0.7)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  StopBgm(120)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  SetUnitPos(local1.boss, local1.x + 0.46, 0.0078, local1.z - 0.71)
  MoveUnit(local1.boss, local1.x + 0.26, 0.0078, local1.z - 0.31)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.z = local1.z - 0.2
  ChangeCameraDist(130, 30)
  MoveCamera(30, local1.x + 0.15, local1.y, local1.z - 0.2)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  StartEmotion(local1.RUCIFY, 0, 96, true)
  WaitTime(0.7)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  SetUnitMotion(local1.boss, 4)
  SetUnitFixMotionFlag(local1.boss, false)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.boss)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.xx = local1.xx + 0.003
    local1.zz = local1.zz - 0.004
    SetUnitPos(local1.boss, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.boss)
  local1.cnt = 6
  while local1.cnt > 0 do
    local1.xx = local1.xx - 0.03
    local1.zz = local1.zz + 0.04
    SetUnitPos(local1.boss, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  Fadeout(true, false, 1, 1)
  WaitFade()
  CreateEffect(local1.x, local1.y, local1.z, 2, 4)
  PlaySe(29)
  ShakeCamera(20, 0.5)
  Fadein(true, false, 10)
  MoveCamera(15, -0.73, 0, 1, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  SetUnitPos(local1.HEROINE, local1.x - 0.1, local1.y, local1.z)
  ClearTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　")
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY, 70, -250)
  SetMesAsync(10)
  SetUnitMotion(local1.RUCIFY, 7)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.RUCIFY)
  local1.cnt = 15
  while local1.cnt > 0 do
    local1.xx = local1.xx - 0.03
    local1.zz = local1.zz + 0.04
    SetUnitPos(local1.RUCIFY, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitMotion(local1.RUCIFY, 8)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  local1.xx, local1.yy, local1.zz = GetUnitPos(local1.RUCIFY)
  local1.cnt = 15
  while local1.cnt > 0 do
    local1.xx = local1.xx - 0.003
    local1.zz = local1.zz + 0.004
    SetUnitPos(local1.RUCIFY, local1.xx, 0.0078, local1.zz)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitMes()
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveUnit(local1.boss, local1.x + 1, local1.y, local1.z - 0.6)
  PlayBgm(27)
  SetUnitDir(0, 4)
  MoveCameraBetween(0, local1.HEROINE, 20)
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.HEROINE, 0)
  WaitTime(1)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  SetEventMoveSpeedRate(0, 1.3)
  SetEventMoveSpeedRate(local1.HEROINE, 1.3)
  MoveCameraToUnit(local1.RUCIFY, 30)
  MoveUnit(0, local1.x + 0.2, local1.y, local1.z + 0.1)
  MoveUnit(local1.HEROINE, local1.x - 0.25, local1.y, local1.z + 0.1)
  SetMesAsync(11)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitMoveUnit(local1.HEROINE)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitMotion(local1.HEROINE, 9)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitMes()
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitMotion(local1.RUCIFY, 9)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(1)
  ClearTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　")
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY, 80, -250)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveUnit(local1.boss, local1.x + 0.6, local1.y, local1.z - 0.5)
  MoveCamera(30, 0.25, 0, -0.2, true)
  PlaySe(90, 64)
  WaitTime(0.5)
  PlaySe(90)
  WaitTime(0.2)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(0, 2)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.3)
  StartAutoEmotion(0, 0, 0.7, 96, true)
  StartAutoEmotion(local1.HEROINE, 0, 0.7)
  WaitTime(0.5)
  MoveUnit(0, 0.11, 0, -0.2, true)
  MoveUnit(local1.HEROINE, 0.3, 0, -0.41, true)
  WaitMoveUnit(local1.HEROINE)
  WaitMoveUnit(0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  local1.bx, local1.by, local1.bz = GetCameraPos()
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.z = local1.z - 0.25
  MoveCamera(10, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  StartAutoEmotion(local1.RUCIFY, 0, 0.7, 70, true, -15)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  MoveCamera(10, local1.bx, local1.by, local1.bz + 0.1)
  WaitMoveCamera()
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.boss)
  local1.z = local1.z - 0.25
  MoveCamera(20, local1.x, local1.y, local1.z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.boss, 3)
  SetUnitFixMotionFlag(local1.boss, false)
  WaitTime(0.2)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(82)
  ShakeCamera(30, 0.5)
  Fadein(true, false, 10)
  WaitFade()
  WaitTime(1.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitPos(local1.boss, local1.x + 0.5, local1.y, local1.z - 0.8)
  UnloadMesData()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  PartyIn(1, 1)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  SetUnitDir(0, 2)
  CharCameraMode(0)
  OnGameFlag(3)
  SetFieldBgmNo(27)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
