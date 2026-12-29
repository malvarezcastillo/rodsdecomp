do
  local local1 = {}
  Fadeout(true, true, 0, 60)
  WaitFade()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0099c.msg")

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

  local1.UNITID = 13
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.MAGI = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.MAGI, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("黒い魔法使い", "Dark Magician　", "Dark Magician　", local1.MAGI)
  x, y, z = GetUnitPos(local1.MAGI)
  SetUnitPos(0, x + 0.2, y, z + 0.4)
  SetUnitPos(local1.PARTNER, x + 0.4, y, z + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.MAGI, 1)
  SetUnitDir(local1.PARTNER, 3)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  x, y, z = GetUnitPos(0)
  SetCameraPos(x, y, z - 0.25 - 0.3)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(0, 22)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.MAGI)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  local local4 = 35
  local local5 = 1
  AddItem(22, local4, local5)
  PlaySe(4, 127)
  SetMes(12)
  WaitTime(0.5)
  StartEmotion(0, 15)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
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
  WaitTime(0.2)
  SetMes(11)
  WaitTime(0.5)
  if GetTrustLv(local1.PTR_NUM) ~= 4 then
    SetTrustLv(local1.PTR_NUM, 4)
    PlaySe(59, 127)
    SetMes(13)
    WaitTime(0.5)
  end
  SetBestOfFreind(local1.PTR_NUM, 1, true)
  SetNoClassChange(local1.PTR_NUM, false)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1853)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.MAGI)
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
