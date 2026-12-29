Fadeout(true, true, 0, 60)
WaitFade()
PartyIn(0, 0)
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 1009-1013
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1017-1029
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1035-1097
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

  LoadMesData("s0043g.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  SetUnitDir(0, 2)
  DeleteAllEnemy()
  local1.BOSSa = LoadUnit(19, 113)
  local1.BOSSb = LoadUnit(19, 113)
  local1.BOSSc = LoadUnit(19, 113)
  local1.BOSSd = LoadUnit(19, 113)
  local1.BOSSe = LoadUnit(19, 113)
  local1.x, local1.y, local1.z = 6.538, 0.0078, -1.895
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.BOSSa, local1.x + 0.7, local1.y, local1.z - 0.7)
  SetUnitPos(local1.BOSSb, local1.x - 0.6 - 0.3, local1.y, local1.z + 0.2 + 0.2)
  SetUnitPos(local1.BOSSc, local1.x - 0.5 - 0.3, local1.y, local1.z + 0.6 + 0.3)
  SetUnitPos(local1.BOSSd, local1.x + 0.7, local1.y, local1.z + 0.4)
  SetUnitPos(local1.BOSSe, local1.x - 0.3, local1.y, local1.z - 0.7)
  SetUnitAlpha(local1.BOSSb, 0, 0.01)
  SetUnitAlpha(local1.BOSSc, 0, 0.01)
  SetUnitAlpha(local1.BOSSd, 0, 0.01)
  SetUnitAlpha(local1.BOSSe, 0, 0.01)
  WaitTime(0.01)
  RegistEnemyAnnihilationScript("/script/sub01/sub_0043h.lbn")
  SetUnitDir(local1.BOSSa, 0)
  SetUnitDir(local1.BOSSb, 2)
  SetUnitDir(local1.BOSSc, 2)
  SetUnitDir(local1.BOSSd, 3)
  SetUnitDir(local1.BOSSe, 1)
  SetEventMoveSpeedRate(local1.BOSSa, 0.3)
  SetEventMoveSpeedRate(local1.BOSSb, 0.3)
  SetEventMoveSpeedRate(local1.BOSSc, 0.3)
  SetEventMoveSpeedRate(local1.BOSSd, 0.3)
  SetEventMoveSpeedRate(local1.BOSSe, 0.3)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  MoveCameraToUnit(0, 1)
  Fadein(true, false, 60)
  WaitFade()
  PlaySe(90)
  StopBgm(0)
  PlayBgm(27)
  SetFieldBgmNo(27)
  StartEmotion(0, 0, local1.EMOON_NORMAL, true)
  WaitTime(1)
  EndEmotion(0)
  MoveCameraToUnit(local1.BOSSa, 15)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x - 0.3, local1.y, local1.z - 0.25 + 0.3)
  WaitMoveCamera()
  PlaySe(90, 64)
  WaitTime(0.5)
  PlaySe(90, 96)
  SetUnitAlpha(local1.BOSSb, 1, 0.5)
  SetUnitAlpha(local1.BOSSc, 1, 0.5)
  MoveUnit(local1.BOSSb, local1.x - 0.6, local1.y, local1.z + 0.2)
  MoveUnit(local1.BOSSc, local1.x - 0.5, local1.y, local1.z + 0.6)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  MoveCameraToUnit(local1.BOSSe, 30)
  WaitMoveCamera()
  SetUnitAlpha(local1.BOSSd, 1, 0.5)
  SetUnitAlpha(local1.BOSSe, 1, 0.5)
  PlaySe(90)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(local1.BOSSa, local1.BOSSd, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 90)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
