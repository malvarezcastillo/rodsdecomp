Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0070e.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1004-1011
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and GetJob(1) == 1 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 0) == false and GetChrType(1) ~= 2 then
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

  local function ShowPersonMessage(number) -- lines 1036-1042
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.UNITID = 83
  local1.CLIFF = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.CLIFF, -0.2341, 0.00781, -0.3667)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ギルド職員 ", "Guild Worker 　", "Guild Worker 　", local1.CLIFF)
  local2, local3, local4 = GetUnitPos(local1.CLIFF)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.5)
  SetUnitPos(local1.PARTNER, local2 + 0.5, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.CLIFF, 1)
  SetUnitDir(local1.PARTNER, 3)
  local1.WAIT_TENNI = 0.2
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_G_MAS = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.CLIFF)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.4)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.4)
  local2, local3, local4 = GetUnitPos(local1.CLIFF)
  MoveCamera(30, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.4)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.4)
  local2, local3, local4 = GetMidpoint(0, local1.CLIFF)
  MoveCamera(30, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.4)
  StartEmotion(0, 2, 96, true)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.4)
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
  WaitTime(0.4)
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  MoveCamera(30, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.7)
  SetUnitDir(0, 2)
  WaitTime(0.7)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(local1.PARTNER, 0)
  ShowPersonMessage(14)
  WaitTime(0.4)
  local2, local3, local4 = GetMidpoint(local1.CLIFF, local1.PARTNER)
  MoveCamera(30, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.4)
  SetBranch(0)
  SetMes(28)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    WaitTime(0.7)
    SetUnitDir(local1.PARTNER, 3)
    SetUnitDir(0, 3)
    WaitTime(0.7)
    SetMes(29)
    WaitTime(0.5)
    SetMes(30)
    WaitTime(0.5)
    SetMes(31)
    WaitTime(0.5)
    SetMes(32)
    WaitTime(0.5)
    StartEmotion(0, 1, 96)
    PlaySe(54)
    WaitTime(1)
    EndEmotion(0)
    WaitTime(0.4)
    SetMes(33)
    WaitTime(0.5)
    SetMes(34)
    WaitTime(0.5)
    SetMes(35)
    WaitTime(0.5)
    SetUnitDir(0, 2)
    WaitTime(0.5)
    StartEmotion(0, 2, 96, true)
    WaitTime(1)
    EndEmotion(0)
    WaitTime(0.4)
    SetMes(36)
    WaitTime(0.5)
    WaitTime(0.4)
    SetUnitDir(local1.PARTNER, 0)
    WaitTime(0.7)
    ShowPersonMessage(37)
    WaitTime(0.4)
    SetUnitDir(local1.PARTNER, 3)
    SetUnitDir(0, 3)
    WaitTime(0.7)
    SetMes(51)
    WaitTime(0.5)
    SetMes(52)
    WaitTime(0.5)
    OnGameFlag(1491)
    SetQuestID(70)
    SetQuestTown(5)
    SetNoClassChange(local1.PTR_NUM, true)
  else
    WaitTime(0.7)
    SetUnitDir(local1.PARTNER, 3)
    SetUnitDir(0, 3)
    WaitTime(0.7)
    SetMes(53)
    WaitTime(0.5)
    SetMes(54)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1490)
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
  Fadein(true, true, 60)
  WaitFade()
end
