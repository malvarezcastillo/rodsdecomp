do
  local local1 = {}
  local local2, local3, local4
  Fadeout(true, true, 0, 60)
  WaitFade()
  StopBgm(60)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0100c.msg")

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
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true then
    local1.PTR_NUM = 1
  else
    local1.PTR_NUM = 2
  end
  local1.CHR_TYPE = GetChrType(local1.PTR_NUM)
  local1.PARTNER = LoadUnit(local1.CHR_TYPE, 0)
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

  local1.UNITID = 78
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.SHAM = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.SHAM, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("不思議な女性", "Mysterious Woman　", "Mysterious Woman　", local1.SHAM)
  local2, local3, local4 = GetUnitPos(local1.SHAM)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 + 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.SHAM, 1)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SHAM)
  SetCameraPos(local2 + 0.05, local3, local4 - 0.25)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(0, 22)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SHAM)
  CreateEffect(local1.x + 0.07, local1.y + 0.2, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  local local7 = 34
  local local8 = 1
  AddItem(22, local7, local8)
  PlaySe(4, 127)
  SetMes(27)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.2)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1, 96, true)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  MoveCamera(30, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 0)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  ShowPersonMessage(12)
  WaitTime(0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  local2, local3, local4 = GetMidpoint(0, local1.SHAM)
  MoveCamera(30, local2 + 0.05, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  if GetTrustLv(local1.PTR_NUM) ~= 4 then
    SetTrustLv(local1.PTR_NUM, 4)
    PlaySe(59, 127)
    SetMes(28)
    WaitTime(0.5)
  end
  SetBestOfFreind(local1.PTR_NUM, 1, true)
  SetNoClassChange(local1.PTR_NUM, false)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1861)
  SetQuestID(-1)
  SetQuestTown(-1)
  HideParty(1, false)
  HideParty(2, false)
  ClearTalkInfo()
  DispExtraCharacter(true)
  UnloadUnit(local1.SHAM)
  UnloadUnit(local1.PARTNER)
  StopBgm(60)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
