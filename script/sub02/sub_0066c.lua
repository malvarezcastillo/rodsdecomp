StopBgm(120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1007-1069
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

  local function MoveCameraToUnit(unit, duration) -- lines 1077-1081
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1085-1097
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1101-1107
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function local9(arg7, arg8) -- lines 1111-1141
    local1.a, local1.b, local1.c = GetUnitPos(arg7)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg8)
    if local1.c <= local1.cc then
      if local1.a <= local1.aa then
        SetUnitDir(arg7, 1)
      else
        SetUnitDir(arg7, 0)
      end
    elseif local1.a <= local1.aa then
      SetUnitDir(arg7, 2)
    else
      SetUnitDir(arg7, 3)
    end
  end

  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  local1.DAN = LoadUnit(21, 92)
  local1.BOSS = LoadUnit(19, 66)
  local1.x, local1.y, local1.z = 0, 0.5078, 12
  local1.ax, local1.y, local1.az = -1.5, 0.5078, 12.7
  SetUnitPos(0, local1.ax - 0.8, local1.y, local1.az + 0.8)
  SetUnitPos(local1.DAN, local1.x, local1.y, local1.z)
  SetUnitPos(local1.BOSS, local1.x + 0.8, local1.y, local1.z - 0.8)
  SetUnitDir(0, 2)
  local9(local1.DAN, local1.BOSS)
  local9(local1.BOSS, local1.DAN)
  SetUnitMotion(local1.DAN, 8)
  SetUnitFixMotionFlag(local1.DAN, false)
  WaitUnitMotion(local1.DAN)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ダン ", "Dan　", "Dan　", local1.DAN, 80)
  local1.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130, 1)
  SetCameraPos(local1.x + 0.2, local1.y, local1.z - 0.25)
  LoadMesData("s0066.msg")
  SetUnitScriptFile(local1.BOSS, "/script/sub02/sub_0066d.lbn")
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  StartEmotion(local1.DAN, 15, 80, false)
  SetUnitMotion(local1.DAN, 9)
  SetUnitFixMotionFlag(local1.DAN, false)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  MoveUnit(0, local1.ax, local1.y, local1.az)
  MoveCamera(30, local1.ax, local1.y, local1.az - 0.25)
  WaitMoveUnit(0)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  EndEmotion(local1.DAN)
  MoveCamera(15, local1.x - 0.1, local1.y, local1.z - 0.1 - 0.25)
  SetEventMoveSpeedRate(0, 1.3)
  MoveUnit(0, local1.x - 0.15, local1.y, local1.z - 0.3)
  WaitMoveUnit(0)
  SetUnitDir(0, 1)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(local1.DAN, 0, 1, 80, true)
  SetUnitDir(local1.DAN, 3)
  SetMes(14)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSS, 90)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1)
  Fadeout(true, true, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.DAN)
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
