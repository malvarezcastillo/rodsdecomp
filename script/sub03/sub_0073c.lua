Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0073c.msg")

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

  local1.UNITID = 86
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.ACHEL = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.ACHEL, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local1.ACHEL)
  local2, local3, local4 = GetUnitPos(local1.ACHEL)
  SetUnitPos(0, local2 - 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 - 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.ACHEL, 0)
  SetUnitDir(local1.PARTNER, 2)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.ACHEL)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  ShowPersonMessage(3)
  SetMes(17)
  WaitTime(0.5)
  SetUnitPos(local1.PTR_NUM, -10, -10, -10)
  PlaySe(193, 127)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 60)
  WaitFade()
  UnitStatusDying(local1.PTR_NUM)
  AddJobExp(local1.PTR_NUM, 500)
  SetMes(39)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  MoveCamera(30, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 1)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  ShowPersonMessage(20)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.ACHEL)
  MoveCamera(45, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  WaitTime(0.7)
  SetMes(35)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.2)
  StartEmotion(0, 15)
  SetMes(37)
  WaitTime(0.5)
  EndEmotion(0)
  StartEmotion(local1.ACHEL, 10)
  WaitTime(1.5)
  EndEmotion(local1.ACHEL)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  if GetTrustLv(local1.PTR_NUM) ~= 4 then
    SetTrustLv(local1.PTR_NUM, 4)
    PlaySe(59, 127)
    SetMes(40)
    WaitTime(0.5)
  end
  SetBestOfFreind(local1.PTR_NUM, 0, true)
  SetNoClassChange(local1.PTR_NUM, false)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1520)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.ACHEL)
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
