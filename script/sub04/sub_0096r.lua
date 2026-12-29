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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  local1.SOL = SearchUnitID(20, 36)
  SetUnitDisp(local1.SOL, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SOL)
  if SearchPartyMember(2) == true and SearchPartyMember(1) == true and CheckGameFlag(1643) == false then
    local1.RUCIFY = LoadUnit(2, 2)
    RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
    SetUnitPos(local1.RUCIFY, local1.x + 0.5, local1.y, local1.z + 0.1)
    TurnToUnit(local1.RUCIFY, local1.SOL)
    local1.HEROINE = LoadUnit(1, 2)
    RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
    SetUnitPos(local1.HEROINE, local1.x + 0.1, local1.y, local1.z + 0.5)
    TurnToUnit(local1.HEROINE, local1.SOL)
  end
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.SOL)
  SetUnitDir(0, 3)
  SetUnitDir(local1.SOL, 1)
  EventCameraMode()
  LoadMesData("s0096e.msg")
  MoveCameraBetween(0, local1.SOL, 1)
  Fadein(true, false, 60)
  WaitFade()
  if GetQuestID() ~= -1 and GetQuestID() ~= 96 then
    SetMes(59)
    WaitTime(0.5)
  elseif CheckGameFlag(1643) == true then
    SetBranch(0)
    SetMes(46)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      SetMes(44)
      WaitTime(0.5)
      SetMes(47)
      WaitTime(0.5)
      OffGameFlag(1643)
      OffGameFlag(1646)
      OffGameFlag(1647)
      OffGameFlag(1648)
      OnGameFlag(1645)
      SetQuestID(-1)
      SetQuestTown(-1)
    else
      SetMes(48)
      WaitTime(0.5)
    end
  elseif SearchPartyMember(2) == true and SearchPartyMember(1) == true then
    SetBranch(0)
    SetMes(49)
    WaitTime(0.5)
    if GetBranchResult() == 0 then
      StartAutoEmotion(local1.SOL, 2, 1)
      WaitTime(1)
      SetMes(50)
      WaitTime(0.5)
      SetMes(51)
      WaitTime(0.5)
      StartAutoEmotion(local1.SOL, 5, 0.9)
      PlaySe(55)
      WaitTime(1)
      SetMes(52)
      WaitTime(0.5)
      SetMes(53)
      WaitTime(0.5)
      SetMes(54)
      WaitTime(0.5)
      StartAutoEmotion(0, 17, 1)
      PlaySe(53)
      WaitTime(1)
      SetMes(35)
      WaitTime(0.5)
      SetMes(36)
      WaitTime(0.5)
      SetMes(58)
      WaitTime(0.5)
      OnGameFlag(1643)
      SetQuestID(96)
      SetQuestTown(5)
    else
      SetMes(44)
      WaitTime(0.5)
      TurnToUnit(local1.RUCIFY, 0)
      SetMes(45)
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
  if local1.HEROINE ~= NULL then
    UnloadUnit(local1.HEROINE)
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
