OnGameFlag(1949)
do
  local local1 = {}

  local function local2(arg1, arg2) -- lines 995-997
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local3(arg3, arg4, arg5) -- lines 999-1005
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(arg5, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function local4(arg6, arg7, arg8, arg9) -- lines 1007-1025
    SetUnitMotion(arg6, 0)
    SetUnitFixMotionFlag(arg6, false)
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    local1.cnt = arg9
    while local1.cnt > 0 do
      local1.a = local1.a + arg7 / arg9
      local1.c = local1.c + arg8 / arg9
      SetUnitPos(arg6, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(arg6, 1)
    SetUnitFixMotionFlag(arg6, false)
  end

  ChangeMap(63, 0, 0)
  DispExtraCharacter(false)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.RUCIFY = LoadUnit(20, 77)
  local1.OBAQa = LoadUnit(19, 21)
  local1.OBAQb = LoadUnit(19, 21)
  local1.x, local1.y, local1.z = 0.05, 0.0078, -0.2
  SetUnitPos(local1.OBAQa, local1.x + 0.2, local1.y + 0.1, local1.z + 0.2)
  SetUnitPos(local1.OBAQb, local1.x - 0.2, local1.y + 0.1, local1.z - 0.2)
  SetUnitPos(local1.RUCIFY, local1.x - 0.4, local1.y, local1.z + 0.4)
  SetUnitPos(0, 0, -1, 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(local1.RUCIFY, 2)
  Set2DEffect(true, 0)
  EventCameraMode()
  LoadMesData("s0045g.msg")
  local3(local1.OBAQa, local1.OBAQb, 1)
  WaitMoveCamera()
  StartEmotion(local1.RUCIFY, 15)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  local2(local1.RUCIFY, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0)
  local4(local1.RUCIFY, -0.05, 0.05, 40)
  SetEventMoveSpeedRate(local1.RUCIFY, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local2(local1.OBAQa, 1)
  ChangeCameraDist(100, 1)
  ShakeCamera(30, 0.5)
  PlaySe(105)
  Fadein(true, false, 10)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local2(local1.OBAQb, 1)
  ChangeCameraDist(100, 1)
  ShakeCamera(30, 0.5)
  PlaySe(105)
  Fadein(true, false, 10)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local2(local1.RUCIFY, 1)
  ChangeCameraDist(100, 1)
  ShakeCamera(30, 0.5)
  PlaySe(105)
  Fadein(true, false, 10)
  WaitFade()
  SetMes(23)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  EndEmotion(local1.RUCIFY)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.OBAQa)
  UnloadUnit(local1.OBAQb)
  Set2DEffect(false)
  ChangeScript("/script/sub02/sub_0055h.lbn")
  return
end
