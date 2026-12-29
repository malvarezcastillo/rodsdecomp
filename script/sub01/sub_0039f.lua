Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = 0
  local local2 = 0
  local local3 = {}
  local local4, local5, local6

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1009-1021
    local3.a, local3.b, local3.c = GetUnitPos(unit1)
    local3.aa, local3.bb, local3.cc = GetUnitPos(unit2)
    local3.a = (local3.a + local3.aa) / 2
    local3.b = (local3.b + local3.bb) / 2
    local3.c = (local3.c + local3.cc) / 2
    MoveCamera(duration, local3.a, local3.b, local3.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1025-1061
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
    local3.a, local3.b, local3.c = GetUnitPos(unit)
    local3.cnt = frames
    while local3.cnt > 0 do
      local3.a = local3.a + distanceX / frames
      local3.c = local3.c + distanceZ / frames
      SetUnitPos(unit, local3.a, local3.b, local3.c)
      WaitFrame(1)
      local3.cnt = local3.cnt - 1
    end
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end

  DispExtraCharacter(false)
  local3.JURI = LoadUnit(21, 91)
  local3.x, local3.y, local3.z = 1.822, 0.0078, -0.04
  SetUnitPos(0, local3.x - 0.25, local3.y, local3.z + 0.3)
  SetUnitPos(local3.JURI, local3.x, local3.y, local3.z)
  SetUnitDir(0, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジュリエッタ ", "Julietta　", "Julietta　", local3.JURI)
  local3.WAIT_TENGO = 0.4
  local3.WAIT_LONG = 1.5
  local3.WAIT_NORMAL = 1
  local3.WAIT_SHORT = 0.7
  local3.DEMOCAMERA_Z = 0.3
  local3.FLAME_CAMERA_TOPFAST = 20
  local3.FLAME_CAMERA_FAST = 30
  local3.FLAME_CAMERA_NORMAL = 45
  local3.FLAME_CAMERA_LATE = 60
  local3.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local4, local5, local6 = GetUnitPos(0)
  SetCameraPos(local4, local5, local6 - local3.DEMOCAMERA_Z)
  WaitTime(0.5)
  local4, local5, local6 = GetUnitPos(local3.JURI)
  MoveCamera(local3.FLAME_CAMERA_FAST, local4, local5, local6 - local3.DEMOCAMERA_Z)
  WaitMoveCamera()
  LoadMesData("s0039.msg")
  PlayBgm(13)
  Fadein(true, false, 60)
  WaitFade()
  LoadMesData("s0039.msg")
  SetBranch(0)
  SetMes(69)
  WaitTime(0.5)
  if GetBranchResult() == 0 then
    if 0 >= GetInviteLimitNum() then
      MoveCameraBetween(local3.JURI, 0, 30)
      StartAutoEmotion(0, 17, 1)
      PlaySe(41)
      SetMes(60)
      WaitTime(0.5)
      WaitTime(0.5)
      SetMes(61)
      WaitTime(0.5)
      OnGameFlag(783)
    else
      MoveCameraBetween(local3.JURI, 0, 30)
      StartAutoEmotion(0, 17, 1)
      PlaySe(41)
      SetMes(62)
      WaitTime(0.5)
      WaitTime(0.5)
      SetMes(63)
      WaitTime(0.5)
      SetBgmVolume(0, 30)
      WaitFrame(30)
      PlaySe(45)
      SetMes(64)
      WaitTime(0.5)
      SetBgmVolume(127, 30)
      WaitTime(0.5)
      SetMes(65)
      WaitTime(0.5)
      OnGameFlag(784)
      AddClearQuestCnt()
      UnloadUnit(SearchUnitID(21, 20))
      local1 = GuildPartyIn(23)
      local2 = 1
      AddGuildFame(50)
    end
  else
    WaitTime(0.5)
    StartAutoEmotion(0, 5, 1)
    PlaySe(55)
    SetMes(58)
    WaitTime(0.5)
    WaitTime(1)
    StartAutoEmotion(local3.JURI, 10, 1.5)
    SetMes(59)
    WaitTime(0.5)
    OnGameFlag(783)
  end
  UnloadMesData()
  Fadeout(true, true, 0, 60)
  WaitFade()
  if local2 == 1 then
    local local9 = 0
    local local10 = 0
    local10 = GetChrType(2)
    if local10 ~= -1 then
      local9 = 1
      PartyOut(2)
    end
    PartyIn(2, local1)
    LevelUp(2, 19, 1)
    LevelUp(2, 29, 0)
    PartyOut(2)
    if local9 == 1 then
      PartyIn(2, local10)
    end
  end
  UnloadUnit(local3.JURI)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  ChangeCameraDist(local3.camera)
  WaitCameraDist()
  CharCameraMode(0)
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(2)
  if local2 == 1 then
    if CheckGameFlag(332) == true then
      ChangeScript("/script/event/famequest_subclear00.lbn")
      return
    elseif CheckGameFlag(334) == true then
      ChangeScript("/script/event/famequest_subclear01.lbn")
      return
    end
  end
  Fadein(true, true, 60)
  WaitFade()
end
