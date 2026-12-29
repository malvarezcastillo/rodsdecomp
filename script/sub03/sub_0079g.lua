Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)

  local function PlacePartyNearHero() -- lines 1033-1095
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

  local function MoveCameraToUnit(unit, duration) -- lines 1103-1107
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1111-1123
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1127-1133
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.ENE1 = LoadUnit(19, 47)
  local1.x, local1.y, local1.z = -4.35, 0.0078, 10.5
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.ENE1, local1.x - 5.4, local1.y, local1.z + 0.3)
  SetEventMoveSpeedRate(local1.ENE1, 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 1)
  SetUnitDir(local1.ENE1, 3)
  EventCameraMode()
  SetUnitScriptFile(local1.ENE1, "/script/sub03/sub_0079i.lbn")
  LoadMesData("s0079g.msg")
  x, y, z = GetUnitPos(0)
  MoveCamera(30, x, y, z + -0.25, false)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(30, -1.78, 0.5, 10.21, false)
  WaitMoveCamera()
  WaitTime(2)
  x, y, z = GetUnitPos(0)
  MoveCamera(30, x + 0.3, y, z + -0.25, false)
  WaitMoveCamera()
  WaitTime(1.5)
  SetUnitPos(local1.ENE1, local1.x + 0.75, local1.y, local1.z + 0.3)
  x, y, z = GetUnitPos(local1.ENE1)
  CreateEffect(x, y + 0.2, z + 0.1, 2, 8, false, 1.5)
  PlaySe(104)
  WaitTime(1.2)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(local1.ENE1, 10, 1.5)
  WaitTime(1.5)
  MoveUnit(local1.ENE1, -0.2, 0, -0.01, true)
  WaitMoveUnit(local1.ENE1)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  WaitFade()
  OffGameFlag(4000)
end
