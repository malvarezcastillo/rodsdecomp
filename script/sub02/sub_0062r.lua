Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  local1.SOL = SearchUnitID(20, 36)
  SetUnitDisp(local1.SOL, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SOL)
  if SearchPartyMember(2) == true and CheckGameFlag(1637) == false then
    local1.RUCIFY = LoadUnit(2, 2)
    RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
    SetUnitPos(local1.RUCIFY, local1.x + 0.4, local1.y, local1.z + 0.2)
    SetUnitDir(local1.RUCIFY, 3)
  end
  SetUnitPos(0, local1.x + 0.25, local1.y, local1.z + 0.4)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.SOL)
  SetUnitDir(0, 3)
  SetUnitDir(local1.SOL, 1)
  EventCameraMode()
  LoadMesData("s0062e.msg")
  MoveCameraBetween(0, local1.SOL, 1)
  Fadein(true, false, 60)
  WaitFade()
  if GetQuestID() ~= -1 and GetQuestID() ~= 62 then
    SetMes(29)
    WaitTime(0.5)
  elseif CheckGameFlag(1637) == true then
    SetBranch(0)
    SetMes(19)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(20)
      WaitTime(0.5)
      SetMes(17)
      WaitTime(0.5)
      WaitTime(0.5)
      SetMes(18)
      WaitTime(0.5)
      OffGameFlag(1637)
      OnGameFlag(1639)
      OffGameFlag(1634)
      OffGameFlag(1635)
      OffGameFlag(1640)
      SetQuestID(-1)
      SetQuestTown(-1)
    else
      SetMes(26)
      WaitTime(0.5)
    end
  elseif SearchPartyMember(2) == true then
    SetBranch(0)
    SetMes(21)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(22)
      WaitTime(0.5)
      SetMes(23)
      WaitTime(0.5)
      OnGameFlag(1637)
      SetQuestID(62)
      SetQuestTown(5)
    else
      SetMes(17)
      WaitTime(0.5)
      SetUnitDir(local1.RUCIFY, 0)
      WaitTime(0.5)
      SetMes(24)
      WaitTime(0.5)
      SetUnitDir(0, 2)
      SetMes(25)
      WaitTime(0.5)
    end
  else
    SetMes(18)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  if local1.RUCIFY ~= NULL then
    UnloadUnit(local1.RUCIFY)
  end
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
