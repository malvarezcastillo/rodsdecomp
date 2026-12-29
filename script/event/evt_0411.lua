do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 992-998
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1000-1022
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

  local function SpinUnit(unit) -- lines 1024-1044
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

  local local5 = GetCameraDist()
  ChangeCameraDist(130)
  LoadMesData("d0411.msg")
  local local6 = LoadUnit(20, 66)
  local local7 = LoadUnit(4, 19)
  local local8 = LoadUnit(20, 57)
  SetUnitPos(0, -0.48, 0.0078, 0)
  SetUnitPos(local6, -0.62, 0.0078, -0.35)
  SetUnitPos(local7, -0.1, 0.0078, 0.2)
  SetUnitPos(local8, 0.4487, 0.0078, 1.417)
  SetUnitDir(0, 1)
  SetUnitDir(local6, 1)
  SetUnitDir(local7, 3)
  SetUnitDir(local8, 3)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local6)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル", "Lisir　", "Lisir　", local7)
  RegistTalkInfoL("ヨルンド", "Yolanda　", "Yolanda　", local8)
  RegistTalkInfoL("女の子", "Girl　", "Girl　", local8)
  EventCameraMode()
  SetCameraPos(-0.3, 0.0078, -0.75)
  WaitTime(1)
  Fadein(true, false, 120)
  MoveCamera(120, -0.3, 0.0078, -0.25)
  WaitFade()
  WaitTime(0.5)
  local local9, local10, local11 = GetUnitPos(local7)
  MoveCamera(20, local9, local10, local11 + -0.25)
  WaitMoveCamera()
  SetUnitDir(local7, 1)
  WaitTime(0.5)
  StartAutoEmotion(local7, 0, 1)
  JumpUnit(local7, 0.5)
  WaitTime(0.3)
  SetMes(0)
  WaitTime(0.5)
  local9, local10, local11 = GetMidpoint(local7, 0)
  MoveCamera(20, local9, local10, local11 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(0, 5)
  SetMes(1)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(local7, 3)
  MoveUnit(local7, -0.3, 0.0078, -0.1)
  WaitTime(0.5)
  SetUnitDir(local7, 1)
  WaitTime(0.5)
  MoveCamera(60, 0.4487, 0.0078, 1.167)
  WaitMoveCamera()
  CharCameraMode(local8)
  WaitTime(1)
  SetMes(2)
  WaitTime(1)
  MoveUnit(local8, 0, 0.0078, 0.15)
  WaitMoveUnit(local8)
  local local12, local13, local14 = GetUnitPos(local8)
  EventCameraMode()
  SetCameraPos(local12, local13, local14 + -0.25)
  local12, local13, local14 = GetMidpoint(local8, local7)
  MoveCamera(30, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(local7, 2, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SpinUnit(local7)
  StartAutoEmotion(local7, 17, 1)
  JumpUnit(local7, 0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local8, 2, 1)
  MoveUnit(local8, -0.1, 0, -0.1, true)
  WaitMoveUnit(local8)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  local12, local13, local14 = GetMidpoint(0, local7)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.3)
  StartAutoEmotion(local7, 0, 1)
  StartAutoEmotion(0, 0, 1)
  JumpUnit(local7, 0.5)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(0, 15, 1)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  StartEmotion(local7, 0)
  WaitTime(1)
  EndEmotion(local7)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetUnitDir(local7, 0)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(local6, local7)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  StartAutoEmotion(local6, 29, 1)
  WaitTime(1.5)
  local12, local13, local14 = GetUnitPos(local7)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local7, 15)
  WaitTime(2)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(1)
  EndEmotion(local7)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  StartEmotion(local7, 18)
  WaitTime(1)
  EndEmotion(local7)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(local7, local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local7, 1)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  StartAutoEmotion(0, 29, 1)
  StartAutoEmotion(local7, 29, 1)
  StartAutoEmotion(local6, 29, 1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local6)
  UnloadUnit(local7)
  UnloadUnit(local8)
  SetGameProgress(408)
  UnloadMesData()
  OffGameFlag(4000)
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local5)
  Fadein(true, false, 120)
  WaitFade()
end
