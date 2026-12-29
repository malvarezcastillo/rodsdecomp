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
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  ChangeMap(19, 0, 0)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0426.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  local1.HEROINE = LoadUnit(1, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.RUCIFY, 0, 0)
  SetUnitAlpha(local1.HEROINE, 0, 0)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitScriptFile(local1.OUGONTYUU, "/script/event/evt_0427.lbn")
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitPos(0, -8.07, 0.0286, -7.07)
  SetUnitPos(local1.OUGONTYUU, -8.07, 0.0286, -4.17)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(local1.x, 0.0078, local1.z + 0.3)
  Fadein(true, false, 120)
  SetUnitAlpha(0, 1, 1)
  MoveUnit(0, 0.1, 0, 1, true)
  WaitTime(0.75)
  SetUnitAlpha(local1.RUCIFY, 1, 1)
  SetUnitPos(local1.RUCIFY, -8.07, 0.0286, -7.07)
  MoveUnit(local1.RUCIFY, 0.3, 0, 0.9, true)
  WaitTime(0.75)
  SetUnitAlpha(local1.HEROINE, 1, 1)
  SetUnitPos(local1.HEROINE, -8.07, 0.0286, -7.07)
  MoveUnit(local1.HEROINE, -0.1, 0, 0.8, true)
  WaitFade()
  MoveCamera(30, 0, 0, 0.3, true)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(1.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  MoveCamera(40, 0, 0, 2, true)
  WaitMoveCamera()
  WaitTime(0.2)
  TurnToUnit(local1.RUCIFY, local1.OUGONTYUU)
  PlayBgm(27)
  WaitTime(0.5)
  MoveCamera(20, 0, 0, -2, true)
  WaitMoveCamera()
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  TurnToUnit(local1.OUGONTYUU, 0)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.OUGONTYUU, 10, 1.5, 50)
  PlaySe(55)
  WaitTime(2)
  MoveUnit(local1.OUGONTYUU, 0.1, 0, -1, true)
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
