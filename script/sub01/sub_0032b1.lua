Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 996-998
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1008-1011
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.NEWS = SearchUnitID(20, 56)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NEWS)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z - 0.3)
  SetUnitDir(0, 0)
  SetUnitDir(local1.NEWS, 2)
  LoadMesData("s0032.msg")
  RegistTalkInfoL("情報屋", "Informant　", "Informant　", local1.NEWS)
  EventCameraMode()
  MoveCameraBetween(0, local1.NEWS, 1)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.NEWS, 15)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.NEWS)
  SetMes(4)
  WaitTime(0.5)
  MoveCamera(60, 0.1, 0, 0.1, true)
  SetEventMoveSpeedRate(local1.NEWS, 0.5)
  MoveUnit(local1.NEWS, 1.5, 0, 1.5, true)
  WaitTime(0.5)
  SetUnitDir(0, 5)
  WaitTime(0.6)
  SetUnitDir(0, 1)
  StartEmotion(0, 10)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(0)
  OnGameFlag(1924)
  ClearTalkInfo()
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  UnloadUnit(local1.NEWS)
  Fadein(true, true, 60)
  WaitFade()
end
