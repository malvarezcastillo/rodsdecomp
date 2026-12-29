Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0042g.msg")

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1009-1039
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1043-1047
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1051-1063
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1067-1123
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

  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitDir(0, 3)
  HideParty(1, true)
  HideParty(2, true)
  local1.BOX = LoadUnit(20, 58)
  SetUnitDir(local1.BOX, 1)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.x, local1.y, local1.z = -1.5, 0.0078, -0.9464999999999999
  SetUnitPos(local1.BOX, local1.x, local1.y, local1.z)
  SetCameraPos(local1.x + 0.8, local1.y, local1.z + 0.8 - 0.25)
  SetUnitPos(0, local1.x + 0.8 + 0.5, local1.y, local1.z + 0.8 + 0.5)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetEventMoveSpeedRate(0, 0.6)
  MoveUnit(0, local1.x + 0.8, local1.y, local1.z + 0.8)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveUnit(0)
  StartEmotion(0, 0, 96, true)
  WaitTime(1)
  EndEmotion(0)
  MoveCameraToUnit(local1.BOX, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(90, 0.1, 0, 0.1, true)
  MoveUnit(0, local1.x + 0.2, local1.y, local1.z + 0.2)
  WaitTime(0.5)
  SetMes(0)
  WaitMoveUnit(0)
  WaitTime(0.5)
  PlaySe(6)
  WaitTime(0.2)
  PlaySe(6)
  WaitTime(0.5)
  WaitTime(0.2)
  PlaySe(6)
  WaitTime(0.2)
  PlaySe(6)
  WaitTime(0.5)
  WaitTime(0.2)
  StartEmotion(0, 5, 96, true)
  PlaySe(55)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  UnloadParts(0, 4)
  UnloadParts(0, 3)
  SetUnitMotion(0, 3)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.3)
  PlaySe(30)
  local2, local3, local4 = GetUnitPos(local1.BOX)
  CreateEffect(local2 + 0.1, local3 + 0.1, local4 + 0.1, 2, 6)
  StopBgm(60)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  ShakeCamera(30, 0.5)
  PlaySe(68)
  local1.BOSS = LoadUnit(19, 111)
  GetUnitPos(local1.BOX)
  SetUnitPos(local1.BOSS, local2, local3, local4)
  SetUnitDir(local1.BOSS, 1)
  SetUnitScriptFile(local1.BOSS, "/script/sub01/sub_0042h.lbn")
  UnloadUnit(local1.BOX)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  MoveUnitBy(0, 0.3, 0.3, 20)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  MoveCameraToUnit(0, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  PlayBgm(27)
  SetFieldBgmNo(27)
  StartEmotion(0, 15)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(0, true)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
