SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1011-1073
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

  local function MoveCameraToUnit(unit, duration) -- lines 1079-1083
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1087-1099
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1103-1109
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1113-1143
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

  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  local1.DAN = LoadUnit(21, 92)
  local1.x, local1.y, local1.z = 0, 0.5078, 13.5
  SetUnitPos(0, local1.x + 0.6, local1.y, local1.z - 0.3)
  SetUnitPos(local1.DAN, local1.x, local1.y, local1.z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ダン ", "Dan　", "Dan　", local1.DAN, 70)
  TurnToUnit(local1.DAN, 0)
  SetUnitDir(0, 2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.DAN, 9)
  SetUnitFixMotionFlag(local1.DAN, false)
  local1.camera = GetCameraDist()
  CharCameraMode(0)
  ChangeCameraDist(130, 1)
  LoadMesData("s0066.msg")
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(5)
  SetFieldBgmNo(5)
  WaitTime(1)
  MoveUnit(0, local1.x + 0.2, local1.y, local1.z - 0.2)
  WaitMoveUnit(0)
  TurnToUnit(0, local1.DAN)
  SetMes(16)
  WaitTime(0.5)
  SetCameraToUnit(0)
  ClearTalkInfo("ダン")
  RegistTalkInfoL("ダン ", "Dan　", "Dan　", local1.DAN)
  WaitTime(0.2)
  MoveCameraBetween(0, local1.DAN, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.DAN, 1)
  SetUnitFixMotionFlag(local1.DAN, false)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.DAN)
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeScript("/script/sub02/sub_0066e.lbn")
  return
end
