OnGameFlag(1949)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 995-997
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 999-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames, changeMotion) -- lines 1007-1029
    if changeMotion == true then
      SetUnitMotion(unit, 0)
      SetUnitFixMotionFlag(unit, false)
    end
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    if changeMotion == true then
      SetUnitMotion(unit, 1)
      SetUnitFixMotionFlag(unit, false)
    end
  end

  ChangeMap(13, 0, 0)
  ChangeCameraDist(100, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(1, 22, 0)
  local1.VISERUK = LoadUnit(3, 5, 1)
  local1.LICIRU = LoadUnit(4, 19, 1)
  local1.SUC = LoadUnit(19, 54)
  SetUnitAlpha(local1.SUC, 0.7, 0.03333333333333333)
  SetUnitMotion(local1.VISERUK, 8)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  local1.x, local1.y, local1.z = -9.22, 0.0078, -8.1
  local1.x2, local1.y2, local1.z2 = local1.x + 0.8, local1.y, local1.z - 1.6
  if GetWorkValue(0) ~= 0 and GetWorkValue(1) ~= 0 then
    local1.x = GetWorkValue(0)
    local1.z = GetWorkValue(1)
  end
  SetUnitPos(local1.VISERUK, local1.x, local1.y, local1.z)
  SetUnitPos(local1.SUC, local1.x2, local1.y2, local1.z2)
  if GetWorkValue(2) ~= 0 and GetWorkValue(3) ~= 0 and GetWorkValue(4) ~= 0 then
    local1.x2 = GetWorkValue(2)
    local1.y2 = GetWorkValue(3)
    local1.z2 = GetWorkValue(4)
    SetUnitOffset(local1.SUC, local1.x2, local1.y2, local1.z2)
  else
    local1.x2, local1.y2, local1.z2 = GetUnitOffset(local1.SUC)
    SetUnitOffset(local1.SUC, local1.x2, local1.y2 + 0.1, local1.z2)
  end
  SetUnitPos(0, local1.x + 0.15, local1.y, local1.z + 0.4)
  SetUnitPos(local1.HEROINE, local1.x + 0.4, local1.y, local1.z + 0.6)
  SetUnitPos(local1.LICIRU, local1.x - 0.3, local1.y, local1.z + 0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.SUC, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0, 70, 250)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK, 70, -250)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU, 50, -250)
  EventCameraMode()
  LoadMesData("s0055.msg")
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetCameraPos(local1.x + 0.3, local1.y, local1.z + -0.25 + 0.1)
  SetUnitMotion(0, 8)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitUnitMotion(0)
  Fadein(true, false, 10)
  WaitFade()
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 15)
  MoveCamera(90, local1.x + 0.15, local1.y, local1.z + -0.25 + 0.2)
  ChangeCameraDist(130, 90)
  SetEventMoveSpeedRate(local1.HEROINE, 0)
  MoveUnitBy(local1.HEROINE, 0.07, 0.07, 45, true)
  SetMes(46)
  WaitTime(0.5)
  WaitCameraDist()
  WaitTime(0.5)
  MoveCameraToUnit(local1.SUC, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.SUC, 7)
  WaitUnitMotion(local1.SUC)
  SetUnitFixMotionFlag(local1.SUC, false)
  MoveCamera(30, 0, 0, -0.05, true)
  ChangeCameraDist(120, 30)
  PlaySe(58)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUC)
  CreateEffect(local1.x, local1.y, local1.z, 2, 214, false, 1.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  UnloadUnit(local1.SUC)
  UnloadUnit(local1.HEROINE)
  local1.HEROINE = LoadUnit(1, 22, 1)
  SetUnitPos(local1.HEROINE, local1.x, local1.y, local1.z)
  SetUnitDir(local1.HEROINE, 2)
  MoveCameraToUnit(local1.HEROINE, 1)
  CreateEffect(local1.x, local1.y, local1.z, 2, 128, false, 1.5)
  PlaySe(4)
  ChangeCameraDist(115, 1)
  Fadein(true, false, 10)
  SetUnitMotion(local1.HEROINE, 7)
  StartEmotion(local1.HEROINE, 0)
  SetMes(47)
  WaitTime(0.5)
  EndEmotion(local1.HEROINE)
  ChangeCameraDist(100, 60)
  Fadeout(true, false, 1, 10)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitCameraDist()
  WaitMoveCamera()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  UnloadMesData()
  ClearTalkInfo()
  ChangeScript("/script/sub02/sub_0055m.lbn")
  return
end
