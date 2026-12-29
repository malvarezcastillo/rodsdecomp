Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0082i.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1004-1011
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and GetJob(1) == 9 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 4 then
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

  local function ShowPersonMessage(number) -- lines 1055-1061
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 85
  local1.MALONE = LoadUnit(20, local1.UNITID)
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  SetUnitPos(local1.CLIFF, local1.X, local1.Y, local1.Z + 0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("マリー ", "Marie　", "Marie　", local1.MALONE)
  local2, local3, local4 = GetUnitPos(local1.MALONE)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.5)
  SetUnitPos(local1.PARTNER, local2 + 0.5, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.MALONE, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MALONE)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  ShowPersonMessage(4)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(32)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(33)
    WaitTime(0.5)
    SetMes(34)
    WaitTime(0.5)
    ShowPersonMessage(35)
    SetMes(49)
    WaitTime(0.5)
    SetMes(50)
    WaitTime(0.5)
    SetMes(51)
    WaitTime(0.5)
    SetMes(52)
    WaitTime(0.5)
    SetMes(53)
    WaitTime(0.5)
    SetMes(54)
    WaitTime(0.5)
    SetMes(55)
    WaitTime(0.5)
    SetMes(56)
    WaitTime(0.5)
    ShowPersonMessage(57)
    SetMes(71)
    WaitTime(0.5)
    SetMes(72)
    WaitTime(0.5)
    OnGameFlag(1721)
    SetQuestID(82)
    SetQuestTown(5)
    SetNoClassChange(local1.PTR_NUM, true)
  else
    SetMes(73)
    WaitTime(0.5)
    SetMes(74)
    WaitTime(0.5)
    SetMes(75)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1720)
  UnloadUnit(local1.MALONE)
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
