Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0081i.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1037-1099
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  DispExtraCharacter(false)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and GetJob(1) == 8 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false and GetChrType(1) ~= 2 then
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

  local function ShowPersonMessage(number) -- lines 1151-1163
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 28
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25
  local1.CLIFF = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.CLIFF, local1.X, local1.Y, local1.Z + 0.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジン ", "Gin　", "Gin　", local1.CLIFF)
  local2, local3, local4 = GetUnitPos(local1.CLIFF)
  SetUnitPos(0, local2 + 0.2, local3, local4 + 0.4)
  SetUnitPos(local1.PARTNER, local2 + 0.4, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.CLIFF, 1)
  SetUnitDir(local1.PARTNER, 3)
  local1.DEMOCAMERA_Z = 0.25
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.CLIFF)
  SetCameraPos(local2 + 0.05, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.CLIFF, 22)
  SetMes(3)
  WaitTime(0.5)
  ShowPersonMessage(4)
  EndEmotion(local1.CLIFF)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  StartEmotion(0, 5)
  SetMes(21)
  WaitTime(0.5)
  EndEmotion(0)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  WaitTime(0.2)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetUnitDir(local1.PARTNER, 0)
  ShowPersonMessage(29)
  SetMes(43)
  WaitTime(0.5)
  WaitTime(0.2)
  SetBranch(0)
  SetMes(44)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  if GetBranchResult() == 0 then
    SetMes(45)
    WaitTime(0.5)
    StartEmotion(local1.CLIFF, 0, 96, true)
    SetMes(46)
    WaitTime(0.5)
    EndEmotion(local1.CLIFF)
    SetMes(47)
    WaitTime(0.5)
    WaitTime(0.2)
    SetMes(48)
    WaitTime(0.5)
    StartAutoEmotion(0, 17, 1, 96, true)
    WaitTime(0.5)
    SetMes(49)
    WaitTime(0.5)
    OnGameFlag(1706)
    SetQuestID(81)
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
  OnGameFlag(1705)
  UnloadUnit(local1.CLIFF)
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
