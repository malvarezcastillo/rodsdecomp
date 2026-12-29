Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 1003-1007
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1011-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1027-1033
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1037-1067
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

  DispExtraCharacter(false)
  local1.SOGUARD = LoadUnit(20, 12)
  local1.x, local1.y, local1.z = 0.8600000000000001, 0.0078, -0.32
  SetUnitPos(0, local1.x - 0.3, local1.y, local1.z + 0.3)
  SetUnitPos(local1.SOGUARD, local1.x, local1.y, local1.z)
  TurnToUnit(0, local1.SOGUARD)
  TurnToUnit(local1.SOGUARD, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ソガード ", "Sogard　", "Sogard　", local1.SOGUARD)
  LoadMesData("s0066.msg")
  local1.camera = GetCameraDist()
  EventCameraMode()
  ChangeCameraDist(130)
  MoveCameraBetween(0, local1.SOGUARD, 1)
  Fadein(true, false, 60)
  WaitFade()
  if GetQuestID() ~= -1 and GetQuestID() ~= 66 then
    SetMes(45)
    WaitTime(0.5)
  else
    SetMes(0)
    WaitTime(0.5)
    SetMes(1)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(2)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(4)
      WaitTime(0.5)
      OnGameFlag(1411)
      SetQuestID(66)
      SetQuestTown(5)
    else
      SetMes(3)
      WaitTime(0.5)
      OnGameFlag(1410)
    end
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1409)
  UnloadUnit(local1.SOGUARD)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
