Fadeout(true, true, 0, 60)
SetBgmVolume(0, 120)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1013-1075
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

  local function MoveCameraToUnit(unit, duration) -- lines 1083-1087
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1091-1103
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1107-1113
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.x, local1.y, local1.z = -4.35, 0.0078, 10.5
  SetUnitPos(0, local1.x, local1.y, local1.z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 1)
  EventCameraMode()
  LoadMesData("s0079i.msg")
  MoveCameraToUnit(0, 1)
  Fadein(true, false, 60)
  WaitTime(0.5)
  PlayBgm(8)
  SetFieldBgmNo(8)
  WaitFade()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitDir(0, 6)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1602)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  SetMapFlag(77)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  Fadein(true, true, 60)
  WaitFade()
end
