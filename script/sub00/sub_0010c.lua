Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0010c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1023-1037
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 23
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.LIM = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.LIM, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リム ", "Liam　", "Liam　", local1.LIM)
  local2, local3, local4 = GetUnitPos(local1.LIM)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.25)
  SetUnitDir(0, 2)
  SetUnitDir(local1.LIM, 0)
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
  local1.EMOON_LIM = 85
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.LIM)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetBranch(0)
  SetMes(1)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    SetMes(2)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(3)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(4)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(5)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(6)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(7)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(8)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(9)
    WaitTime(0.5)
    SetBranch(0)
    SetMes(10)
    WaitTime(0.5)
    SetMes(11)
    WaitTime(0.5)
    PlaySe(4, 127)
    SetMes(13)
    WaitTime(0.5)
    OnGameFlag(451)
    OnGameFlag(452)
    AddGuildFame(50)
    AddClearQuestCnt()
  elseif GetBranchResult() == 1 then
    SetMes(12)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(450)
  UnloadUnit(local1.LIM)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  if CheckGameFlag(332) == true then
    ChangeScript("/script/event/famequest_subclear00.lbn")
    return
  elseif CheckGameFlag(334) == true then
    ChangeScript("/script/event/famequest_subclear01.lbn")
    return
  end
  Fadein(true, true, 60)
  WaitFade()
end
