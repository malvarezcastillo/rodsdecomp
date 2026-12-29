Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0049c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1003-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1012-1031
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local1.UNITID = 24
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.AICHEL = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.AICHEL, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("アーシェル ", "Ashley　", "Ashley　", local1.AICHEL)
  local2, local3, local4 = GetUnitPos(local1.AICHEL)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.AICHEL, 0)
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
  local1.EMOON_AICHEL = 90
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.AICHEL)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.AICHEL, 2, local1.EMOON_AICHEL, true)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.AICHEL)
  WaitTime(local1.WAIT_TENGO)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(local1.AICHEL)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetMidpoint(0, local1.AICHEL)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  PlaySe(193, 127)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 60)
  WaitFade()
  AddJobExp(0, 300)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 1, local1.EMOON_NORMAL)
  PlaySe(54)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(local1.AICHEL, 2, local1.EMOON_AICHEL, true)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(local1.AICHEL)
  WaitTime(local1.WAIT_TENGO)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 2, local1.EMOON_NORMAL, true)
  WaitTime(local1.WAIT_NORMAL)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(9)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  local2, local3, local4 = GetMidpoint(0, local1.AICHEL)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(local1.WAIT_TENGO)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(local1.WAIT_TENGO)
  StartEmotion(0, 10, local1.EMOON_NORMAL)
  WaitTime(local1.WAIT_LONG)
  EndEmotion(0)
  WaitTime(local1.WAIT_TENGO)
  SetMes(13)
  WaitTime(0.5)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(960)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.AICHEL)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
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
