Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0086g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1021-1035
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

  local function ShowPersonMessage(number) -- lines 1085-1097
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 12
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.SELLER = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.SELLER, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.SELLER)
  local2, local3, local4 = GetUnitPos(local1.SELLER)
  SetUnitPos(0, local2 - 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 - 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  SetUnitDir(local1.SELLER, 0)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SELLER)
  SetCameraPos(local2 - 0.05, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  CreateEffect(local1.x + 0.07, local1.y + 0.15, local1.z - 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.SELLER, 10)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.5)
  EndEmotion(local1.SELLER)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SELLER)
  CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.15, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(4, 127)
  SetMes(11)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.SELLER)
  UnloadUnit(local1.PARTNER)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(3)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
