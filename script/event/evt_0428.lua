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

  local function TurnToUnit(unit, target) -- lines 1073-1103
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
  OnGameFlag(4001)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  OnGameFlag(4004)
  ChangeMap(18, 2, 0)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0428.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.HEROINE = LoadUnit(1, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.OUGONTYUU, 1)
  SetUnitPos(0, 3, 0, -8.8)
  SetUnitPos(local1.OUGONTYUU, 2.5, 0, -9.5)
  SetUnitPos(local1.RUCIFY, -8.3, 0, 5.3)
  SetUnitPos(local1.HEROINE, -7.7, 0, 5.1)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.RUCIFY, 0, 0)
  SetUnitAlpha(local1.HEROINE, 0, 0)
  SetUnitScriptFile(local1.OUGONTYUU, "/script/event/evt_0429.lbn")
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(3.3, 0, -9.05)
  Fadein(true, false, 120)
  WaitFade()
  WaitTime(1)
  SetUnitAlpha(0, 1, 0.5)
  MoveUnit(0, 3.9, 0.0078, -8.8)
  WaitTime(0.5)
  MoveCamera(30, 0.3, 0, 0.1, true)
  WaitTime(0.5)
  SetUnitPos(local1.HEROINE, 3, 0, -8.8)
  SetUnitAlpha(local1.HEROINE, 1, 0.5)
  MoveUnit(local1.HEROINE, 3.75, 0.0078, -9.05)
  WaitTime(0.7)
  SetUnitPos(local1.RUCIFY, 3, 0, -8.8)
  SetUnitAlpha(local1.RUCIFY, 1, 0.5)
  MoveUnit(local1.RUCIFY, 3.6, 0.0078, -8.55)
  SetUnitDir(0, 2)
  WaitMoveUnit(local1.RUCIFY)
  SetUnitDir(local1.HEROINE, 3)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(0)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 10)
  WaitTime(2)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  TurnToUnit(0, local1.HEROINE)
  WaitTime(0.5)
  SetMes(4)
  StopBgm(120)
  WaitTime(0.5)
  TurnToUnit(0, local1.OUGONTYUU)
  TurnToUnit(local1.RUCIFY, local1.OUGONTYUU)
  EndEmotion(local1.HEROINE)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.OUGONTYUU, 5, 1, 50)
  PlaySe(55)
  WaitTime(1.5)
  MoveCamera(20, 3.6, 0, -9.05)
  WaitMoveCamera()
  PlayBgm(27)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  SetFieldBgmNo(27)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
