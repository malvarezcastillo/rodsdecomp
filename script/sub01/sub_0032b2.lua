do
  local local1 = {}
  LoadMesData("s0032.msg")
  local1.NEWS = SearchUnitID(20, 56)
  RegistTalkInfoL("情報屋", "Informant　", "Informant　", local1.NEWS)
  if CheckGameFlag(1922) == false then
    Fadeout(true, true, 0, 60)
    WaitFade()

    local function MoveCameraToUnit(unit, duration) -- lines 1004-1006
      local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
      MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
    end

    local function MoveCameraBetween(unit1, unit2, duration) -- lines 1008-1014
      local1.a, local1.b, local1.c = GetUnitPos(unit1)
      local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
      local1.ra = (local1.a + local1.aa) / 2
      local1.rb = (local1.b + local1.bb) / 2
      local1.rc = (local1.c + local1.cc) / 2
      MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
    end

    local function SetCameraToUnit(unit) -- lines 1016-1019
      EventCameraMode()
      local1.a, local1.b, local1.c = GetUnitPos(unit)
      SetCameraPos(local1.a, local1.b, local1.c + -0.25)
    end

    local1.camera = GetCameraDist()
    ChangeCameraDist(130, 1)
    WaitCameraDist()
    local1.x, local1.y, local1.z = GetUnitPos(local1.NEWS)
    SetUnitPos(0, local1.x + 0.3, local1.y, local1.z - 0.3)
    SetUnitDir(0, 0)
    SetUnitDir(local1.NEWS, 2)
    EventCameraMode()
    MoveCameraBetween(0, local1.NEWS, 1)
    Fadein(true, false, 60)
    WaitFade()
    SetMes(1)
    WaitTime(0.5)
    MoveCamera(60, -0.25, 0.0078, -1.45)
    WaitMoveCamera()
    WaitTime(1.5)
    MoveCameraBetween(0, local1.NEWS, 30)
    WaitMoveCamera()
    WaitTime(0.5)
    SetMes(46)
    WaitTime(0.5)
    Fadeout(true, false, 0, 60)
    WaitFade()
    SetUnitDir(local1.NEWS, 0)
    OnGameFlag(1922)
    CharCameraMode(0)
    ChangeCameraDist(local1.camera, 1)
    WaitCameraDist()
    Fadein(true, true, 60)
    WaitFade()
  else
    SetMes(1)
    WaitTime(0.5)
    SetMes(46)
    WaitTime(0.5)
    UnloadMesData()
    ClearTalkInfo()
  end
end
