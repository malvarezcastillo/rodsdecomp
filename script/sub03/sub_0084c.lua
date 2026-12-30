Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0084c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1015-1029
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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1099-1111
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local1.UNITID = 3
  local1.bUNITID = 6
  local1.EXCHR_X, local1.EXCHR_Y, local1.EXCHR_Z = GetUnitPos(SearchUnitID(20, 3))
  local1.bX, local1.bY, local1.bZ = GetUnitPos(SearchUnitID(20, local1.bUNITID))
  local1.ACHELL = LoadUnit(20, local1.UNITID)
  local1.G_MAS = LoadUnit(20, local1.bUNITID)
  SetUnitPos(local1.ACHELL, local1.EXCHR_X, local1.EXCHR_Y, local1.EXCHR_Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジェニー ", "Jenny　", "Jenny　", local1.ACHELL)
  RegistTalkInfo(GetUnitName(local1.PARTNER), local1.PARTNER)
  RegistTalkInfoL("ギルドマスター ", "Guildmaster　", "Guildmaster　", local1.G_MAS)
  local2, local3, local4 = GetUnitPos(local1.ACHELL)
  SetUnitPos(0, local2 - 0.2, local3, local4 + 0.2)
  SetUnitPos(local1.PARTNER, local2, local3, local4 + 0.4)
  SetUnitPos(local1.G_MAS, local2 - 0.7, local3, local4 + 0.1)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  SetUnitDir(local1.ACHELL, 0)
  SetUnitDir(local1.G_MAS, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.ACHELL)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.ACHELL, 2, 96, true)
  SetMes(0)
  WaitTime(0.5)
  EndEmotion(local1.ACHELL)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(0, 10, 96)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(0, 1)
  WaitTime(0.3)
  SetMes(8)
  WaitTime(0.5)
  SetUnitDir(local1.PARTNER, 3)
  WaitTime(0.5)
  ShowPersonMessage(9)
  WaitTime(0.3)
  SetMes(23)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.G_MAS, 30)
  SetMes(24)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(0, 7)
  WaitTime(0.3)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  WaitTime(0.3)
  MoveCameraBetween(0, local1.ACHELL, 60)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.G_MAS, 30)
  SetMes(29)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  MoveCameraBetween(0, local1.ACHELL, 60)
  WaitTime(1.2)
  local local8 = 30
  local local9 = 1
  AddItem(22, local8, local9)
  PlaySe(4, 127)
  SetMes(52)
  WaitTime(0.5)
  WaitTime(WAIT_TENGO) -- Original bug: WAIT_TENGO is nil
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetMes(37)
  WaitTime(0.5)
  SetUnitDir(local1.PARTNER, 3)
  WaitTime(0.5)
  ShowPersonMessage(38)
  if GetTrustLv(local1.PTR_NUM) ~= 4 then
    SetTrustLv(local1.PTR_NUM, 4)
    PlaySe(59, 127)
    SetMes(53)
    WaitTime(0.5)
  end
  SetBestOfFreind(local1.PTR_NUM, 1, true)
  SetNoClassChange(local1.PTR_NUM, false)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1753)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.ACHELL)
  UnloadUnit(local1.G_MAS)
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
