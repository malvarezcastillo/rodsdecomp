OnGameFlag(1949)
OnGameFlag(4015)
do
  local local1 = {}

  local function local2(arg1, arg2) -- lines 996-998
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local3(arg3, arg4, arg5) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(arg5, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function local4(arg6) -- lines 1008-1011
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function local5(arg7, arg8, arg9, arg10, arg11) -- lines 1013-1035
    if arg11 == true then
      SetUnitMotion(arg7, 0)
      SetUnitFixMotionFlag(arg7, false)
    end
    local1.a, local1.b, local1.c = GetUnitPos(arg7)
    local1.cnt = arg10
    while local1.cnt > 0 do
      local1.a = local1.a + arg8 / arg10
      local1.c = local1.c + arg9 / arg10
      SetUnitPos(arg7, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    if arg11 == true then
      SetUnitMotion(arg7, 1)
      SetUnitFixMotionFlag(arg7, false)
    end
  end

  ChangeMap(8, 3, 0)
  DeleteAllEnemy()
  OnGameFlag(4000)
  DispExtraCharacter(false)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.LICIRU = LoadUnit(21, 19, 28, 15)
  local1.MASTER = LoadUnit(21, 26, 38, 10)
  local1.x, local1.y, local1.z = 6.15, 0.0078, 1.8
  SetUnitPos(local1.LICIRU, local1.x - 1, local1.y, local1.z)
  SetUnitPos(local1.MASTER, local1.x, local1.y, local1.z)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.MASTER, 0)
  Set2DEffect(true, 0)
  EventCameraMode()
  LoadMesData("s0055.msg")
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x - 0.2, local1.y, local1.z + -0.25)
  StartEmotion(local1.LICIRU, 15)
  Fadein(true, false, 30)
  SetEventMoveSpeedRate(local1.LICIRU, 0)
  local5(local1.LICIRU, -0.2, 0, 60, true)
  WaitTime(0.7)
  CharCameraMode(local1.LICIRU)
  local5(local1.LICIRU, -0.2, 0, 60, true)
  SetEventMoveSpeedRate(local1.LICIRU, 1.5)
  MoveUnit(local1.LICIRU, -2.5, 0, 0, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x, local1.y, local1.z = local1.x - 0.5, local1.y, local1.z + 0.3
  CreateEffect(local1.x, local1.y, local1.z, 2, 64)
  WaitTime(0.4)
  CreateEffect(local1.x, local1.y, local1.z, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  Pass()
  StopSe(-1, 120)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x, local1.y, local1.z = local1.x - 0.7, local1.y, local1.z - 0.2
  CreateEffect(local1.x, local1.y, local1.z, 2, 64)
  WaitTime(0.4)
  CreateEffect(local1.x, local1.y, local1.z, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  Pass()
  StopSe(-1, 120)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x1, local1.y, local1.z1 = local1.x - 1, local1.y, local1.z + 0.3
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 64)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x2, local1.y, local1.z2 = local1.x - 0.9, local1.y, local1.z - 0.3
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 64)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x3, local1.y, local1.z3 = local1.x - 1, local1.y, local1.z + 0.1
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 64)
  WaitTime(0.1)
  WaitTime(0.1)
  EndEmotion(local1.LICIRU)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 10)
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  WaitTime(0.1)
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  WaitTime(0.1)
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  Pass()
  StopSe(-1, 120)
  WaitTime(0.1)
  StartAutoEmotion(local1.LICIRU, EMO_EXCL, 1)
  SetUnitMotion(local1.LICIRU, 7)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local5(local1.LICIRU, 0.1, 0, 30, false)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.7)
  local4(local1.LICIRU)
  local2(local1.MASTER, 45)
  WaitMoveCamera()
  local1.x, local1.y, local1.z = GetUnitPos(local1.MASTER)
  PlaySe(92)
  CreateEffect(local1.x, local1.y, local1.z, 2, 24)
  SetUnitMotion(local1.MASTER, 6)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local2(local1.LICIRU, 1)
  WaitMoveCamera()
  Fadein(true, false, 10)
  StartEmotion(local1.LICIRU, 15)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x1, local1.y, local1.z1 = local1.x - 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 64)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x2, local1.y, local1.z2 = local1.x + 0.27, local1.y, local1.z + 0.27
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 64)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x3, local1.y, local1.z3 = local1.x - 0.4, local1.y, local1.z + 0
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 64)
  WaitTime(0.1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x4, local1.y, local1.z4 = local1.x + 0.4, local1.y, local1.z + 0
  CreateEffect(local1.x4, local1.y, local1.z4, 2, 64)
  WaitTime(0.1)
  EndEmotion(local1.LICIRU)
  SetMesAsync(41)
  SetUnitMotion(local1.LICIRU, 7)
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x1, local1.y, local1.z1 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x2, local1.y, local1.z2 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x3, local1.y, local1.z3 = local1.x - 0.27, local1.y, local1.z + 0.27
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x4, local1.y, local1.z4, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x4, local1.y, local1.z4 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x4, local1.y, local1.z4, 2, 64)
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x1, local1.y, local1.z1 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x2, local1.y, local1.z2 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x2, local1.y, local1.z2, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x3, local1.y, local1.z3 = local1.x - 0.27, local1.y, local1.z + 0.27
  CreateEffect(local1.x3, local1.y, local1.z3, 2, 64)
  WaitTime(0.1)
  CreateEffect(local1.x4, local1.y, local1.z4, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x4, local1.y, local1.z4 = local1.x + 0.27, local1.y, local1.z - 0.27
  CreateEffect(local1.x4, local1.y, local1.z4, 2, 64)
  Fadeout(true, false, 1, 30)
  CreateEffect(local1.x1, local1.y, local1.z1, 2, 65, false, 1.5)
  ShakeCamera(30, 0.5)
  PlaySe(131)
  Pass()
  StopSe(-1, 120)
  WaitFade()
  ClearMes()
  ShakeCamera(0, 0)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.MASTER)
  OffGameFlag(4000)
  Set2DEffect(false)
  ChangeScript("/script/sub02/sub_0055j.lbn")
  return
end
