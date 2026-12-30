Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0082c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1017-1031
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1035-1047
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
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

  local function ShowPersonMessage(number) -- lines 1099-1111
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 85
  local1.bUNITID = 14
  local1.MALONE = LoadUnit(20, local1.UNITID)
  local1.G_MAS = LoadUnit(20, local1.bUNITID)
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.bX, local1.bY, local1.bZ = GetUnitPos(SearchUnitID(20, local1.bUNITID))
  SetUnitPos(local1.CLIFF, local1.X, local1.Y, local1.Z + 0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("マリー ", "Marie　", "Marie　", local1.MALONE)
  RegistTalkInfoL("ギルドマスター ", "Guildmaster　", "Guildmaster　", local1.G_MAS)
  local2, local3, local4 = GetUnitPos(local1.MALONE)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.5)
  SetUnitPos(local1.PARTNER, local2 + 0.5, local3, local4 + 0.3)
  SetUnitPos(local1.G_MAS, local2 + 0.2, local3, local4 - 1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.MALONE, 1)
  SetUnitDir(local1.G_MAS, 0)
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
  StartAutoEmotion(local1.MALONE, 1, 1)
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
  StartEmotion(0, 15, 96, true)
  WaitTime(1)
  EndEmotion(0)
  SetMes(15)
  WaitTime(0.5)
  ShowPersonMessage(16)
  SetMes(30)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(local1.MALONE, 2)
  SetMes(31)
  WaitTime(0.5)
  MoveCameraBetween(local1.MALONE, local1.G_MAS, 30)
  WaitTime(0.3)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  MoveCameraBetween(local1.MALONE, 0, 30)
  WaitTime(0.3)
  SetMes(34)
  WaitTime(0.5)
  WaitTime(0.3)
  SetUnitDir(local1.MALONE, 1)
  SetMes(35)
  WaitTime(0.5)
  WaitTime(0.3)
  local local8 = 28
  local local9 = 1
  AddItem(22, local8, local9)
  PlaySe(4, 127)
  SetMes(74)
  WaitTime(0.5)
  WaitTime(WAIT_TENGO) -- Original bug: WAIT_TENGO is nil
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07 - 0.15, local1.y + 0.25, local1.z, 2, 236)
  PlaySe(115, 60)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  ShowPersonMessage(41)
  SetMes(55)
  WaitTime(0.5)
  SetMes(56)
  WaitTime(0.5)
  SetMes(57)
  WaitTime(0.5)
  SetMes(58)
  WaitTime(0.5)
  SetMes(59)
  WaitTime(0.5)
  ShowPersonMessage(60)
  if GetTrustLv(local1.PTR_NUM) ~= 4 then
    SetTrustLv(local1.PTR_NUM, 4)
    PlaySe(59, 127)
    SetMes(75)
    WaitTime(0.5)
  end
  SetBestOfFreind(local1.PTR_NUM, 1, true)
  SetNoClassChange(local1.PTR_NUM, false)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1722)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.MALONE)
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
