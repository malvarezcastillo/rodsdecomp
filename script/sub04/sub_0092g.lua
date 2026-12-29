SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
LoadMesData("s0092g.msg")
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1005-1067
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

  local function MoveCameraToUnit(unit, duration) -- lines 1069-1073
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local1.BOSS = LoadUnit(19, 98)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(local1.BOSS, -0.0087, 0.0078, 4.973389)
  SetUnitPos(0, 0.0034, 0.0078, 7.8813)
  SetUnitDir(0, 4)
  SetUnitDir(local1.BOSS, 0)
  HideParty(1, true)
  HideParty(2, true)
  SetUnitScriptFile(local1.BOSS, "/script/sub04/sub_0092h.lbn")
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110, 1)
  EventCameraMode()
  MoveCameraToUnit(0, 1)
  WaitMoveCamera()
  WaitTime(0.5)
  PlayBgm(22)
  SetFieldBgmNo(22)
  Fadein(true, false, 60)
  WaitFade()
  MoveCameraToUnit(local1.BOSS, 50)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.BOSS, 3)
  SetUnitFixMotionFlag(local1.BOSS, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  CreateEffect(local1.x - 0.3, local1.y, local1.z + 0.3, 2, 64)
  DPRINT(2)
  PlaySe(140)
  WaitFrame(30)
  CreateEffect(local1.x - 0.3, local1.y, local1.z + 0.3, 2, 65)
  WaitFrame(20)
  CreateEffect(local1.x + 0.3, local1.y, local1.z + 0.3, 2, 64)
  PlaySe(140)
  WaitFrame(30)
  CreateEffect(local1.x + 0.3, local1.y, local1.z + 0.3, 2, 65)
  WaitTime(2)
  MoveCameraToUnit(0, 50)
  WaitMoveCamera()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
