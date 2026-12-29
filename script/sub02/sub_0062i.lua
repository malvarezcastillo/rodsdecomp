Fadeout(true, true, 0, 60)
SetBgmVolume(0, 120)
WaitFade()
do
  local local1 = {}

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
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1085-1097
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1101-1107
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  DispExtraCharacter(false)
  local1.RUCIFY = LoadUnit(2, 19)
  local1.GIRL = LoadUnit(20, 41)
  local1.x, local1.y, local1.z = -8.6, 0.0078, -8
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.RUCIFY, local1.x + 0.2, local1.y, local1.z + 0.2)
  SetUnitPos(local1.GIRL, local1.x + 1.1, local1.y, local1.z - 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("子供", "Kid　", "Kid　", local1.GIRL)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.GIRL, 0)
  EventCameraMode()
  LoadMesData("s0062i.msg")
  MoveCameraBetween(0, local1.RUCIFY, 1)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  Fadein(true, false, 60)
  WaitTime(0.5)
  PlayBgm(5)
  SetFieldBgmNo(5)
  WaitFade()
  WaitTime(1)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, 0.2, 0, -0.5, true)
  WaitMoveUnit(local1.RUCIFY)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  x, y, z = GetUnitPos(local1.GIRL)
  MoveCamera(30, 0.3, 0, -0.3, true)
  MoveUnit(0, x - 0.4, y, z)
  MoveUnit(local1.RUCIFY, x - 0.2, y, z + 0.2)
  WaitMoveUnit(0)
  SetUnitDir(0, 6)
  WaitTime(0.5)
  MoveCameraBetween(local1.GIRL, local1.RUCIFY, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.GIRL)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OnGameFlag(1640)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  Fadein(true, true, 60)
  WaitFade()
end
