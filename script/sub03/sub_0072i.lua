Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0072i.msg")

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

  local function ShowPersonMessage(number) -- lines 1081-1093
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 41
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.G_MAN = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.G_MAN, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ギルド関係者", "Guild Worker　", "Guild Worker　", local1.G_MAN, 90)
  local2, local3, local4 = GetUnitPos(local1.G_MAN)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.2)
  SetUnitPos(local1.PARTNER, local2 - 0.1, local3, local4 + 0.4)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  SetUnitDir(local1.G_MAN, 0)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.G_MAN)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(0)
  StartEmotion(local1.G_MAN, 2, 86)
  SetMes(7)
  WaitTime(0.5)
  EndEmotion(local1.G_MAN)
  SetMes(8)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07, local1.y + 0.2, local1.z - 0.07, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.G_MAN, 22, 86)
  SetMes(9)
  WaitTime(0.5)
  StartEmotion(0, 5)
  PlaySe(55)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(0)
  EndEmotion(local1.G_MAN)
  OnGameFlag(1514)
  UnloadUnit(SearchUnitID(20, local1.UNITID))
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(3)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.G_MAN)
  UnloadUnit(local1.G_MAN)
  if SearchUnitID(20, local1.UNITID) ~= -1 then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  Fadein(true, true, 60)
  WaitFade()
end
