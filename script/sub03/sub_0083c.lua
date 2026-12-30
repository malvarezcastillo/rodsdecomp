Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function TurnToUnit(unit, target) -- lines 1005-1035
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0083c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1049-1063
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

  local function ShowPersonMessage(number) -- lines 1115-1127
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 10
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.BLITZ = LoadUnit(20, local1.UNITID)
  local1.G_MAS = LoadUnit(20, 16)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ブリッツ ", "Fritz　", "Fritz　", local1.BLITZ)
  RegistTalkInfoL("ギルドマスター ", "Guildmaster　", "Guildmaster　", local1.G_MAS)
  SetUnitPos(local1.BLITZ, local1.X, local1.Y, local1.Z)
  SetUnitPos(local1.G_MAS, local1.X + 0.2, local1.Y, local1.Z - 0.2)
  SetUnitPos(0, local1.X + 0.3, local1.Y, local1.Z + 0.5)
  SetUnitPos(local1.PARTNER, local1.X + 0.5, local1.Y, local1.Z + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetUnitDir(local1.BLITZ, 1)
  SetUnitDir(local1.G_MAS, 1)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.BLITZ)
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
  TurnToUnit(0, local1.PARTNER)
  SetMes(4)
  WaitTime(0.5)
  TurnToUnit(local1.PARTNER, 0)
  ShowPersonMessage(5)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  TurnToUnit(0, local1.BLITZ)
  TurnToUnit(local1.PARTNER, local1.BLITZ)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  local local8 = 31
  local local9 = 1
  AddItem(22, local8, local9)
  PlaySe(4, 127)
  SetMes(52)
  WaitTime(0.5)
  WaitTime(WAIT_TENGO) -- Original bug: WAIT_TENGO is nil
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
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  TurnToUnit(0, local1.PARTNER)
  SetMes(34)
  WaitTime(0.5)
  TurnToUnit(local1.PARTNER, 0)
  ShowPersonMessage(35)
  SetMes(49)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1)
  WaitTime(1.5)
  TurnToUnit(0, local1.BLITZ)
  TurnToUnit(local1.PARTNER, local1.BLITZ)
  SetMes(50)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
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
  OnGameFlag(1742)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.BLITZ)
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
