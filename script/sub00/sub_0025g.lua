SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1001-1063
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

  local function MoveCameraToUnit(unit, duration) -- lines 1065-1067
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1069-1075
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  LoadMesData("s0025g.msg")
  DispExtraCharacter(false)
  local local8 = LoadUnit(19, 65)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  local1.x, local1.y, local1.z = -0.385498, 1.506592, -1.520752
  SetUnitPos(local8, local1.x, local1.y, local1.z)
  SetUnitPos(0, 0.39502, 1.505859, -2.037598)
  SetUnitDir(local8, 2)
  SetUnitDir(0, 0)
  HideParty(1, true)
  HideParty(2, true)
  DPRINT("before setting camera")
  SetUnitScriptFile(local8, "/script/sub00/sub_0025h.lbn")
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
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitFixMotionFlag(0, false)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  MoveCameraToUnit(local8, 30)
  WaitMoveCamera()
  WaitTime(2)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitFrame(30)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(2)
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
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
