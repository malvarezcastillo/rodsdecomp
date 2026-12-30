OnGameFlag(4015)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1061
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

  local1.x, local1.y, local1.z = 0

  local function GetMidpoint(unit1, unit2) -- lines 1065-1077
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1079-1109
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

  Fadeout(true, true, 0, 30)
  WaitFade()
  HideParty(1, true)
  HideParty(2, true)
  DeleteAllEnemy()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  OnGameFlag(4000)
  LoadMesData("d0434.msg")
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(20, 66)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, -12, 0.0078, -5.364)
  SetUnitPos(local1.RUCIFY, -12.3, 0.0078, -5.264)
  SetUnitPos(local1.HEROINE, -12.1, 0.0078, -4.9639999999999995)
  SetUnitDir(0, 4)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 2)
  local1.NPC = LoadUnit(21, 2, 15, 2)
  SetUnitDir(local1.NPC, 1)
  SetUnitPos(local1.NPC, -10, 0.0078, -10)
  SetUnitMotion(local1.NPC, 8)
  SetUnitFixMotionFlag(local1.NPC, false)
  StartEmotion(local1.NPC, 12, 60, false, -92)
  PlacePartyNearHero()
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  TurnToUnit(0, local1.NPC)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(0)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(1)
  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(77)
  ChangeMap(21, 0, 0)
  DeleteAllEnemy()
  local1.NPC = LoadUnit(21, 2, 15, 2)
  SetUnitDir(local1.NPC, 1)
  SetUnitPos(local1.NPC, -10, 0.0078, -10)
  SetUnitMotion(local1.NPC, 8)
  SetUnitFixMotionFlag(local1.NPC, false)
  StartEmotion(local1.NPC, 12, 60, false, -92)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(20, 66)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("冒険者", "Adventurer　", "Adventurer　", local1.NPC, 80)
  SetUnitPos(0, -9.8, 0.0078, -9.7)
  SetUnitPos(local1.HEROINE, -9.4, 0.0078, -9.2)
  SetUnitPos(local1.RUCIFY, -9.6, 0.0078, -9.35)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 3)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.NPC)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x - 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  ShakeCamera(5, 0.2)
  PlaySe(55)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z + 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  local1.cnt = 10
  local1.x, local1.y, local1.z = GetUnitPos(0)
  while local1.cnt > 0 do
    local1.x = local1.x - 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  ShakeCamera(5, 0.2)
  PlaySe(55)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 10
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z + 0.002
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  EndEmotion(local1.NPC)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(local1.NPC, 0, 1, 60, false, -92)
  PlaySe(41)
  WaitTime(1.5)
  SetUnitMotion(local1.NPC, 9)
  SetUnitFixMotionFlag(local1.NPC, false)
  StartAutoEmotion(local1.NPC, 10, 1.5, 70)
  WaitTime(2)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.RUCIFY, local1.NPC)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.NPC, 15, 1.5, 80)
  WaitTime(1.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(1)
  SetUnitMotion(local1.NPC, 1)
  SetUnitFixMotionFlag(local1.NPC, false)
  WaitTime(1)
  ClearTalkInfo()
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("冒険者", "Adventurer　", "Adventurer　", local1.NPC)
  SetMes(6)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(7)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.NPC, 0.5)
  MoveUnit(local1.NPC, 0.8, 0, 0.1, true)
  MoveCamera(90, 0.3, 0, 0.05, true)
  WaitTime(0.5)
  TurnToUnit(0, local1.NPC)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.NPC)
  WaitTime(0.5)
  TurnToUnit(local1.HEROINE, local1.NPC)
  WaitMoveUnit(local1.NPC)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  MoveUnit(0, 0.3, 0, -0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  TurnToUnit(local1.NPC, 0)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  StartAutoEmotion(0, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  TurnToUnit(local1.HEROINE, 0)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.NPC)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  StartAutoEmotion(0, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(13)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.NPC)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  ChangeCameraDist(camera) -- Original bug: camera is nil. It should be local1.camera
  OffGameFlag(4000)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
