Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function TurnToUnit(unit, target) -- lines 1000-1030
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

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0083e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1045-1052
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and GetJob(1) == 12 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 3 then
    local1.PTR_NUM = 1
  else
    local1.PTR_NUM = 2
  end
  local1.CHR_ID = GetChrType(local1.PTR_NUM)
  local1.PARTNER = LoadUnit(local1.CHR_ID, 0)
  local1.UNITNAME = GetUnitName(local1.PTR_NUM)
  SetUnitNameID(local1.PTR_NUM)
  RegistTalkInfoL(local1.UNITNAME, local1.UNITNAME, local1.UNITNAME, local1.PARTNER)
  local1.PERSON = GetPerson(local1.PTR_NUM) + 1
  local1.SEX = GetChrSex(local1.PTR_NUM)

  local function ShowPersonMessage(number) -- lines 1096-1102
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 10
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.BLITZ = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.BLITZ, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ブリッツ ", "Fritz　", "Fritz　", local1.BLITZ)
  local2, local3, local4 = GetUnitPos(local1.BLITZ)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.5)
  SetUnitPos(local1.PARTNER, local2 + 0.5, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.BLITZ, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.BLITZ)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(1)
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
  StartAutoEmotion(0, 10, 1.5)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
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
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(20)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(21)
    WaitTime(0.5)
    SetMes(22)
    WaitTime(0.5)
    SetMes(23)
    WaitTime(0.5)
    TurnToUnit(0, local1.PARTNER)
    SetMes(24)
    WaitTime(0.5)
    TurnToUnit(local1.PARTNER, 0)
    ShowPersonMessage(25)
    TurnToUnit(0, local1.BLITZ)
    SetMes(39)
    WaitTime(0.5)
    TurnToUnit(local1.PARTNER, local1.BLITZ)
    SetMes(40)
    WaitTime(0.5)
    SetMes(41)
    WaitTime(0.5)
    SetMes(42)
    WaitTime(0.5)
    SetMes(43)
    WaitTime(0.5)
    SetMes(44)
    WaitTime(0.5)
    SetMes(45)
    WaitTime(0.5)
    OnGameFlag(1741)
    SetQuestID(83)
    SetQuestTown(5)
    SetNoClassChange(local1.PTR_NUM, true)
  else
    SetMes(46)
    WaitTime(0.5)
    SetMes(47)
    WaitTime(0.5)
    SetMes(48)
    WaitTime(0.5)
    SetMes(49)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1740)
  UnloadUnit(local1.BLITZ)
  UnloadUnit(local1.PARTNER)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
