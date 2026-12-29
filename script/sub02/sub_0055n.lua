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

  ChangeMap(13, 0, 0)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(1, 22)
  local1.VISERUK = LoadUnit(3, 5, 1)
  SetUnitMotion(local1.VISERUK, 8)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  local1.x, local1.y, local1.z = -9.22, 0.0078, -8.1
  local1.x2, local1.y2, local1.z2 = local1.x + 0.8, local1.y, local1.z - 1.6
  if GetWorkValue(0) ~= 0 and GetWorkValue(1) ~= 0 then
    local1.x = GetWorkValue(0)
    local1.z = GetWorkValue(1)
  end
  SetUnitPos(local1.VISERUK, local1.x, local1.y, local1.z)
  SetUnitPos(0, local1.x + 0.15, local1.y, local1.z + 0.4)
  SetUnitPos(local1.HEROINE, local1.x + 0.4, local1.y, local1.z + 0.6)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.VISERUK, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE, 80)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK, 70, -250)
  EventCameraMode()
  SetCameraPos(-8.877, 0.0078, -8.35)
  LoadMesData("s0055.msg")
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetUnitMotion(0, 8)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 9)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  ChangeCameraDist(100, 210)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(1)
  Fadeout(true, false, 1, 30)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.HEROINE)
  UnloadMesData()
  ClearTalkInfo()
  ChangeScript("/script/sub02/sub_0055o.lbn")
  return
end
