Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0072j.msg")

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
  if GetChrType(1) ~= -1 and GetJob(1) == 5 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 3 then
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

  local function ShowPersonMessage(number) -- lines 1085-1097
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 84
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.X = local1.X
  local1.RICKS = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.RICKS, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local1.RICKS)
  local2, local3, local4 = GetUnitPos(local1.RICKS)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 + 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.RICKS, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.RICKS)
  SetCameraPos(local2, local3, local4 - 0.25)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.RICKS, 22)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  EndEmotion(local1.RICKS)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  ShowPersonMessage(6)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(25)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(26)
    WaitTime(0.5)
    SetMes(27)
    WaitTime(0.5)
    StartEmotion(0, 1)
    PlaySe(54)
    WaitTime(0.5)
    SetMes(28)
    WaitTime(0.5)
    EndEmotion(0)
    SetMes(29)
    WaitTime(0.5)
    SetMes(30)
    WaitTime(0.5)
    SetMes(31)
    WaitTime(0.5)
    SetUnitDir(0, 2)
    WaitTime(0.5)
    SetMes(32)
    WaitTime(0.5)
    SetUnitDir(local1.PARTNER, 0)
    ShowPersonMessage(33)
    SetMes(47)
    WaitTime(0.5)
    WaitTime(0.2)
    SetMes(48)
    WaitTime(0.5)
    SetUnitDir(0, 3)
    SetUnitDir(local1.PARTNER, 3)
    SetMes(49)
    WaitTime(0.5)
    OnGameFlag(1509)
    SetQuestID(72)
    SetQuestTown(5)
    SetNoClassChange(local1.PTR_NUM, true)
  else
    SetMes(50)
    WaitTime(0.5)
    SetMes(51)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1508)
  UnloadUnit(local1.RICKS)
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
