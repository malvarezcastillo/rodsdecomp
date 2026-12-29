Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 997-999
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1001-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1009-1012
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  StopBgm(60)
  local1.camera = GetCameraDist()
  ChangeCameraDist(100, 1)
  WaitCameraDist()
  EventCameraMode()
  LoadMesData("s0108e.msg")
  EventCameraMode()
  DispExtraCharacter(false)
  local1.OLAV = SearchUnitID(20, 53)
  SetUnitDisp(local1.OLAV, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OLAV)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.OLAV, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("オラヴ ", "Olav　", "Olav　", local1.OLAV)
  WaitTime(1)
  PlayBgm(13)
  MoveCameraBetween(0, local1.OLAV, 1)
  WaitMoveCamera()
  Fadein(true, false, 60)
  WaitFade()
  if GetQuestID() ~= -1 and GetQuestID() ~= 108 then
    SetMes(46)
    WaitTime(0.5)
  elseif CheckGameFlag(635) == false then
    SetBranch(0)
    SetMes(36)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      OnGameFlag(635)
      SetQuestID(108)
      SetQuestTown(5)
      SetMes(37)
      WaitTime(0.5)
      SetMes(38)
      WaitTime(0.5)
      SetMes(42)
      WaitTime(0.5)
      SetMes(43)
      WaitTime(0.5)
    else
      SetMes(39)
      WaitTime(0.5)
      SetMes(40)
      WaitTime(0.5)
    end
  else
    SetBranch(0)
    SetMes(44)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(39)
      WaitTime(0.5)
      SetMes(40)
      WaitTime(0.5)
      OffGameFlag(635)
      OnGameFlag(641)
      SetQuestID(-1)
      SetQuestTown(-1)
    else
      SetMes(41)
      WaitTime(0.5)
      SetMes(42)
      WaitTime(0.5)
      SetMes(43)
      WaitTime(0.5)
    end
  end
  Fadeout(true, false, 0, 60)
  StopBgm(60)
  WaitFade()
  CharCameraMode(0)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  PlayBgm(2)
  Fadein(true, true, 60)
  WaitFade()
end
