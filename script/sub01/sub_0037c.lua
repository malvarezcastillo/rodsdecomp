Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  local local5 = 0
  local local6 = 0

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  DispExtraCharacter(false)
  local1.LOW = LoadUnit(21, 90)
  SetUnitPos(0, 1.15, 0.0078, 0.38)
  SetUnitPos(local1.LOW, 1.5, 0.0078, 0.15)
  SetUnitDir(0, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ローレック ", "Rolek　", "Rolek　", local1.LOW)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  LoadMesData("s0037.msg")
  local2, local3, local4 = GetUnitPos(local1.LOW)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  PlayBgm(13)
  Fadein(true, false, 60)
  WaitFade()
  SetBranch(0)
  SetMes(21)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if 0 >= GetInviteLimitNum() then
      StartAutoEmotion(local1.LOW, 10, 1)
      WaitTime(0.5)
      SetMes(14)
      WaitTime(0.5)
      OnGameFlag(770)
    else
      WaitTime(0.5)
      SetMes(15)
      WaitTime(0.5)
      WaitTime(0.5)
      StartAutoEmotion(local1.LOW, 0, 2)
      SetMes(16)
      WaitTime(0.5)
      WaitTime(0.5)
      SetMes(17)
      WaitTime(0.5)
      WaitTime(0.5)
      SetMes(18)
      WaitTime(0.5)
      SetBgmVolume(0, 30)
      WaitFrame(30)
      PlaySe(45)
      SetMes(19)
      WaitTime(0.5)
      SetBgmVolume(127, 30)
      WaitTime(0.5)
      SetMes(20)
      WaitTime(0.5)
      OnGameFlag(771)
      AddClearQuestCnt()
      AddGuildFame(50)
      local5 = GuildPartyIn(22)
      local6 = 1
    end
  else
    StartAutoEmotion(local1.LOW, 10, 1)
    WaitTime(1)
    SetMes(22)
    WaitTime(0.5)
  end
  UnloadMesData()
  Fadeout(true, true, 0, 60)
  WaitFade()
  if local6 == 1 then
    local local8 = 0
    local local9 = 0
    local9 = GetChrType(2)
    if local9 ~= -1 then
      local8 = 1
      PartyOut(2)
    end
    PartyIn(2, local5)
    LevelUp(2, 19, 1)
    LevelUp(2, 29, 0)
    PartyOut(2)
    if local8 == 1 then
      PartyIn(2, local9)
    end
  end
  UnloadUnit(local1.LOW)
  if local6 == 1 then
    local local10, local11 = SearchUnitID(21, 4, 2)
    if local10 ~= -1 then
      UnloadUnit(local10)
    end
    if local11 ~= -1 then
      UnloadUnit(local11)
    end
  end
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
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
