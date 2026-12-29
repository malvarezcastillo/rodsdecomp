do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 995-1051
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local function GetMidpoint(unit1, unit2) -- lines 1055-1067
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1071-1093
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

  local function SpinUnit(unit) -- lines 1095-1135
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

  HideParty(1, true)
  HideParty(2, true)
  Fadeout(true, true, 0, 60)
  WaitFade()
  WaitMoveUnit(0)
  OnGameFlag(4001)
  OnGameFlag(4004)
  local local6 = GetCameraDist()
  ChangeCameraDist(130)
  LoadMesData("d0413.msg")
  local local7 = LoadUnit(20, 66)
  local local8 = LoadUnit(4, 19)
  local local9 = LoadUnit(20, 60)
  local local10 = LoadUnit(20, 61)
  SetEventMoveSpeedRate(0, 1)
  local local11 = LoadUnit(20, 59)
  SetUnitPos(0, -15.15, 0.0078, -4.25)
  SetUnitPos(local7, -14.9, 0.0078, -4.375)
  SetUnitPos(local8, -14.65, 0.0078, -4.5)
  SetUnitPos(local11, -16.5, 0.0078, -6.25)
  SetEventMoveSpeedRate(local11, 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local7, 3)
  SetUnitDir(local8, 3)
  SetUnitDir(local9, 3)
  SetUnitDir(local10, 3)
  SetUnitDir(local11, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local7)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local8)
  RegistTalkInfoL("赤いハチマキの男", "Man with Red Bandana　", "Man with Red Bandana　", local9)
  RegistTalkInfoL("髪飾りの女", "Pretentious Woman　", "Pretentious Woman　", local10)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  MoveUnit(0, -1, 0, -1.5, true)
  MoveUnit(local7, -1, 0, -1.5, true)
  MoveUnit(local8, -1, 0, -1.5, true)
  WaitTime(2.5)
  StartEmotion(0, 1)
  WaitMoveUnit(0)
  WaitTime(0.5)
  EventCameraMode()
  x, y, z = GetUnitPos(0)
  SetCameraPos(x, y, z + -0.25)
  SetMes(0)
  EndEmotion(0)
  WaitTime(0.5)
  local local12, local13, local14 = GetUnitPos(local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  CharCameraMode(local8)
  StartEmotion(local8, 4)
  WaitTime(1)
  MoveUnit(local8, -16.48, 0.0078, -6.5)
  MoveCamera(30, 0, 0, -0.4, true)
  WaitMoveUnit(local8)
  SetUnitDir(local8, 0)
  WaitTime(0.25)
  SetUnitDir(local11, 2)
  WaitTime(0.5)
  EndEmotion(local8)
  WaitTime(0.5)
  StartEmotion(local8, 35)
  WaitTime(1)
  StartAutoEmotion(local11, 2, 1, 50)
  WaitTime(1)
  EndEmotion(local8)
  WaitTime(1)
  StartEmotion(local8, 6)
  WaitTime(1)
  EndEmotion(local8)
  WaitTime(0.5)
  EventCameraMode()
  local12, local13, local14 = GetUnitPos(local8)
  SetCameraPos(local12, local13, local14 + -0.25)
  local12, local13, local14 = GetMidpoint(0, local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  SetMes(2)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  WaitTime(0.5)
  MoveUnit(0, -16.3, 0.0078, -6.2)
  WaitTime(0.25)
  MoveUnit(local7, -16.05, 0.0078, -6)
  MoveCamera(20, -16.3, 0.0078, -6.4)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitTime(1)
  SetEventMoveSpeedRate(0, 0.5)
  StartAutoEmotion(0, 23, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(1)
  StartAutoEmotion(local7, 1, 1)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetUnitDir(local8, 1)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local8, 10)
  WaitTime(1.5)
  EndEmotion(local8)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(2)
  SetMes(9)
  StartEmotion(0, 0)
  StartEmotion(local7, 0)
  StartEmotion(local8, 0)
  WaitTime(1)
  EndEmotion(0)
  EndEmotion(local7)
  EndEmotion(local8)
  SetUnitDir(0, 1)
  SetUnitDir(local7, 1)
  SetUnitDir(local8, 1)
  WaitTime(0.5)
  SetUnitDir(local11, 1)
  MoveCamera(60, -14.4, 0.0078, -4.35)
  SetUnitPos(local9, -14.25, 0.0078, -4.1)
  SetUnitPos(local10, -14.55, 0.0078, -3.9)
  WaitTime(1.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  MoveCamera(100, -1.6, 0, -2, true)
  MoveUnit(local9, -1.3, 0, -2, true)
  MoveUnit(local10, -1.2, 0, -2, true)
  WaitMoveUnit(local9)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(1)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(local10, local9)
  MoveCamera(20, local12 + 0.1, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  local12, local13, local14 = GetUnitPos(local8)
  MoveCamera(30, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  JumpUnit(local8, 0.5)
  CharCameraMode(local8)
  MoveUnit(local8, 0.275, 0, 0, true)
  WaitMoveUnit(local8)
  EventCameraMode()
  local12, local13, local14 = GetUnitPos(local8)
  SetCameraPos(local12, local13, local14 + -0.25)
  local12, local13, local14 = GetMidpoint(local8, local9)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  SetMes(16)
  WaitTime(0.5)
  StartAutoEmotion(local9, 0, 1)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  StartAutoEmotion(local8, 0, 1)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(1)
  MoveUnit(local7, -0.15, 0, 0.1, true)
  WaitMoveUnit(local7)
  SetUnitDir(local7, 3)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(0, local7)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local9, 0)
  SetUnitDir(local10, 0)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetUnitDir(local7, 1)
  WaitTime(0.5)
  MoveUnit(0, 0.3, 0, 0, true)
  WaitTime(0.5)
  SetUnitDir(local9, 3)
  SetUnitDir(local10, 3)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(0, local10)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetUnitDir(local7, 3)
  StartEmotion(local7, 29)
  WaitTime(1)
  EndEmotion(local7)
  WaitTime(1)
  SetUnitDir(local8, 1)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(0, local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local8, 15)
  WaitTime(1)
  EndEmotion(local8)
  WaitTime(1)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(1)
  SetUnitDir(0, 1)
  SetUnitDir(local7, 1)
  SetUnitDir(local8, 1)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(0, local9)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(0, local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local8, 10)
  WaitTime(1)
  SetMes(29)
  EndEmotion(local8)
  WaitTime(1)
  SetMes(30)
  WaitTime(0.5)
  MoveUnit(0, -0.32, 0, 0, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  StartAutoEmotion(0, 22, 1)
  WaitTime(1)
  StartAutoEmotion(local11, 2, 1, 50)
  WaitTime(1.5)
  MoveUnit(0, 0.32, 0, 0, true)
  MoveUnit(local11, 0.47, 0, 0, true)
  WaitMoveUnit(0)
  MoveUnit(0, 0.2, 0, -0.25, true)
  local12, local13, local14 = GetMidpoint(0, local9)
  WaitMoveUnit(0)
  SetUnitDir(0, 0)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveUnit(local10, -0.1, 0, -0.1, true)
  WaitMoveUnit(local10)
  WaitTime(0.5)
  StartAutoEmotion(local10, 22, 1.5)
  WaitTime(0.5)
  SpinUnit(local10)
  WaitTime(1.5)
  StartAutoEmotion(local11, 3, 1, 50)
  WaitTime(1.5)
  StartAutoEmotion(local9, 2, 1)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(1)
  SetEventMoveSpeedRate(local11, 0.7)
  MoveUnit(local9, 1.3, 0, 2, true)
  MoveUnit(local10, 1.2, 0, 2, true)
  MoveUnit(local11, 0.35, 0, 0.5, true)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitMoveUnit(local11)
  SetUnitDir(local11, 3)
  WaitTime(0.3)
  StartAutoEmotion(local11, 2, 1, 50)
  WaitTime(1)
  MoveUnit(local11, 1.05, 0, 1.5, true)
  WaitTime(3)
  local12, local13, local14 = GetMidpoint(0, local8)
  MoveCamera(20, local12, local13, local14 + -0.25 + 0.1)
  WaitTime(1)
  SetUnitDir(0, 3)
  SetUnitDir(local8, 1)
  SetUnitDir(local7, 3)
  WaitTime(1)
  SetMes(33)
  WaitTime(1)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  StartAutoEmotion(local8, 1, 1)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(1)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  StartEmotion(local8, 15)
  local1.frm = 40
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local8)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local8)
  local1.x01 = local1.x01 - 0.1
  while local1.frm > 0 do
    local1.r = (40 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local8, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.5)
  local1.frm = 40
  local1.x00, local1.y00, local1.z00 = GetUnitPos(local8)
  local1.x01, local1.y01, local1.z01 = GetUnitPos(local8)
  local1.x01 = local1.x01 - 0.1
  while local1.frm > 0 do
    local1.r = (40 - local1.frm) / 40 / 4
    local1.x0 = local1.x00 + (local1.x01 - local1.x00) * local1.r
    local1.y0 = local1.y00 + (local1.y01 - local1.y00) * local1.r
    local1.z0 = local1.z00 + (local1.z01 - local1.z00) * local1.r
    SetUnitPos(local8, local1.x0, local1.y0, local1.z0)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  EndEmotion(local8)
  WaitTime(1)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  local12, local13, local14 = GetMidpoint(local7, local8)
  MoveCamera(20, local12, local13, local14 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(40)
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local7)
  UnloadUnit(local8)
  UnloadUnit(local9)
  UnloadUnit(local10)
  UnloadUnit(local11)
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4004)
  SetGameProgress(409)
  UnloadMesData()
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local6)
  OffGameFlag(4001)
  Fadein(true, true, 60)
  WaitFade()
end
