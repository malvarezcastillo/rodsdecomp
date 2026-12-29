SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
LoadMesData("s0090h.msg")
do
  local local1 = {}
  local local2, local3, local4

  local function SetCameraToUnit(unit) -- lines 1003-1006
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1008-1012
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1013-1019
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1024-1086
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

  DispExtraCharacter(false)
  local1.BOSSa = LoadUnit(19, 81)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("？？？ ", "???　", "???　", local1.BOSSa)
  SetUnitPos(0, 2.4047, 0.0078, 6.7451)
  SetUnitPos(local1.BOSSa, 2.9768, 0.0078, 5.4838)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOSSa, 0)
  SetUnitScriptFile(local1.BOSSa, "/script/sub04/sub_0090i.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.2)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  EventCameraMode()
  MoveCameraToUnit(0, 1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  PlayBgm(28)
  SetFieldBgmNo(28)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSSa, 30)
  WaitMoveCamera()
  CharCameraMode(local1.BOSSa)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveUnit(local1.BOSSa, -0.1, 0, 0.2, true)
  WaitMoveUnit(local1.BOSSa)
  SetCameraToUnit(local1.BOSSa)
  WaitFrame(1)
  MoveCameraBetween(0, local1.BOSSa, 60)
  WaitMoveCamera()
  SetMes(4)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSSa, 60)
  WaitMoveCamera()
  CharCameraMode(local1.BOSSa)
  SetMes(5)
  WaitTime(0.5)
  MoveUnit(local1.BOSSa, -0.1, 0, 0.2, true)
  WaitMoveUnit(local1.BOSSa)
  SetCameraToUnit(local1.BOSSa)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  PlaySe(105)
  ChangeCameraDist(110, 1)
  ShakeCamera(30, 0.5)
  Fadein(true, false, 10)
  WaitFrame(6)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  PlaySe(394)
  CreateEffect(local1.x, local1.y, local1.z, 2, 237)
  CreateEffect(local1.x, local1.y, local1.z, 2, 180)
  WaitFade()
  SetMes(7)
  WaitTime(0.5)
  MoveCameraToUnit(0, 60)
  WaitFrame(40)
  SetMes(8)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
