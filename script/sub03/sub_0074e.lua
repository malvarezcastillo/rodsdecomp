Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0074e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1017-1031
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and GetJob(1) == 3 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false then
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

  local function ShowPersonMessage(number) -- lines 1083-1095
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 81
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.GIDA = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.GIDA, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local1.GIDA)
  local2, local3, local4 = GetUnitPos(local1.GIDA)
  SetUnitPos(0, local2 - 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 - 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.GIDA, 0)
  SetUnitDir(local1.PARTNER, 2)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.GIDA)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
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
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  WaitTime(0.2)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetUnitDir(local1.PARTNER, 1)
  ShowPersonMessage(26)
  WaitTime(0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(40)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(41)
    WaitTime(0.5)
    WaitTime(0.5)
    SetMes(42)
    WaitTime(0.5)
    SetMes(43)
    WaitTime(0.5)
    WaitTime(0.5)
    SetMes(44)
    WaitTime(0.5)
    WaitTime(0.5)
    SetMes(45)
    WaitTime(0.5)
    WaitTime(0.5)
    SetMes(46)
    WaitTime(0.5)
    StartEmotion(0, 10)
    WaitTime(1.5)
    EndEmotion(0)
    OnGameFlag(1527)
    SetQuestID(74)
    SetQuestTown(5)
    SetNoClassChange(local1.PTR_NUM, true)
  else
    SetMes(47)
    WaitTime(0.5)
    SetMes(48)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1526)
  UnloadUnit(local1.GIDA)
  UnloadUnit(local1.PARTNER)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
