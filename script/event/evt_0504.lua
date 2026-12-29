do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 995-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1011-1033
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function SpinUnit(unit) -- lines 1035-1075
    local1.dir = GetUnitDir(unit)
    local1.dir2 = local1.dir + 1
    local1.dir3 = local1.dir2 + 1
    local1.dir4 = local1.dir3 + 1
    if local1.dir4 > 3 then
      local1.dir4 = local1.dir4 - 4
    end
    if local1.dir3 > 3 then
      local1.dir3 = local1.dir3 - 4
    end
    if local1.dir2 > 3 then
      local1.dir2 = local1.dir2 - 4
    end
    SetUnitDir(unit, local1.dir4)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir3)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir2)
    WaitFrame(6)
    SetUnitDir(unit, local1.dir)
  end

  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  LoadMesData("d0504.msg")
  OnGameFlag(4000)
  local local5 = LoadUnit(19, 81)
  local1.KPR = SearchUnitID(20, 18)
  if local1.KPR ~= -1 then
    UnloadUnit(local1.KPR)
  end
  local1.HIROINE = LoadUnit(20, 66)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  HideParty(0, false)
  SetUnitPos(0, -0.2013, 0.0078, 0.067)
  SetUnitPos(local1.HIROINE, -0.04, 0.0078, -0.4)
  SetUnitPos(local1.LICIRU, -0.3, 0.0078, -0.5)
  SetUnitPos(local1.VISERUK, -0.453, 0.0078, 0.317)
  SetUnitPos(local1.RUCIFY, 0.4513, 0.0078, -0.317)
  SetUnitPos(local5, 0.2, 0.05, 0.067)
  SetEventMoveSpeedRate(local1.HIROINE, 0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HIROINE, 0)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.RUCIFY, 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("ダークナイト ", "Dark Knight　", "Dark Knight　", local5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  EventCameraMode()
  x, y, z = GetMidpoint(0, local5)
  SetCameraPos(x, y, z + -0.25)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  x, y, z = GetMidpoint(local1.HIROINE, local1.HIROINE)
  MoveCamera(30, x, y, z + -0.25 + 0.1)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.HIROINE, 15, 1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  x, y, z = GetUnitPos(local5)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(2)
  WaitTime(0.5)
  x, y, z = GetMidpoint(0, local5)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  x, y, z = GetMidpoint(0, 0)
  MoveCamera(30, x, y, z + -0.25)
  ChangeCameraDist(100, 20)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(5)
  WaitTime(0.5)
  x, y, z = GetMidpoint(0, local5)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local5, 0.12)
  SetEventMoveSpeedRate(0, 0.1)
  local1.frm = 20
  local1.x00, local1.y00, local1.z00 = GetUnitPos(0)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(0)
  local1.x01 = local1.x01 + 0.12
  local1.x10, local1.y10, local1.z10 = GetUnitPos(local5)
  local1.x11, local1.y11, local1.z11 = GetUnitPos(local5)
  local1.x11 = local1.x11 - 0.12
  while local1.frm > 0 do
    local1.r = (20 - local1.frm) / 20
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    SetUnitPos(0, local1.x0, local1.y00, local1.z00)
    local1.x1 = local1.x10 + (local1.x11 - local1.x10) * local1.r
    SetUnitPos(local5, local1.x1, local1.y10, local1.z10)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  local1.x0, local1.y0, local1.z0 = GetUnitPos(0)
  local1.x1, local1.y1, local1.z1 = GetUnitPos(local5)
  CreateEffect(local1.x0, local1.y0 + 0.2, local1.z0, 2, 129)
  WaitTime(0.5)
  CreateEffect(local1.x1, local1.y1 + 0.2, local1.z1, 2, 117)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  ChangeCameraDist(130)
  x, y, z = GetUnitPos(0)
  SetCameraPos(x, y, z + -0.25 - 0.2)
  WaitTime(3)
  SetUnitMotion(0, 8)
  SetUnitFixMotionFlag(0, false)
  SetUnitPos(local5, 10.2, 0.05, 0.2)
  Fadein(true, false, 120)
  WaitFade()
  WaitTime(1)
  StartEmotion(local1.HIROINE, 0)
  StartEmotion(local1.LICIRU, 0)
  StartEmotion(local1.VISERUK, 0)
  StartEmotion(local1.RUCIFY, 0)
  WaitTime(1)
  EndEmotion(local1.HIROINE)
  EndEmotion(local1.LICIRU)
  EndEmotion(local1.VISERUK)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  x, y, z = GetUnitPos(0)
  MoveUnit(local1.HIROINE, x + 0.15, y, z - 0.15)
  MoveUnit(local1.LICIRU, x - 0.25, y, z - 0.2)
  MoveUnit(local1.VISERUK, x - 0.2, y, z + 0.2)
  MoveUnit(local1.RUCIFY, x + 0.25, y, z)
  WaitMoveUnit(local1.HIROINE)
  SetUnitMotion(local1.HIROINE, 9)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  StartEmotion(local1.HIROINE, 15)
  SetUnitDir(local1.HIROINE, 0)
  SetUnitDir(local1.VISERUK, 2)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local1.HIROINE)
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeScript("/script/event/evt_0505.lbn")
  return
end
