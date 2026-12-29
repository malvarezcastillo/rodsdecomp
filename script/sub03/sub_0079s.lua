do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1061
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

  LoadMesData("s0079s.msg")

  local function MoveCameraToUnit(unit, duration) -- lines 1075-1079
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1083-1095
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1099-1105
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  DeleteAllEnemy()
  local1.OTTAR = LoadUnit(20, 56)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAR)
  local1.x, local1.y, local1.z = -8.35, 0.0078, 10.5
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.OTTAR, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitDir(0, 0)
  SetUnitDir(local1.OTTAR, 2)
  MoveCameraBetween(0, local1.OTTAR, 1)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(local1.OTTAR, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 7, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(8)
  WaitTime(0.5)
  StartEmotion(local1.OTTAR, 15)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(local1.OTTAR)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.9)
  PlaySe(55)
  WaitTime(1)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.OTTAR)
  OnGameFlag(1603)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
