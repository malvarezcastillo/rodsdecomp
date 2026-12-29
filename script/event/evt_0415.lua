do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 997-1009
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1013-1035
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

  local local4 = GetCameraDist()
  local local5, local6, local7
  ChangeCameraDist(130)
  LoadMesData("d0415.msg")
  local local8 = LoadUnit(1, 19)
  local local9 = LoadUnit(4, 19)
  SetUnitPos(0, -0.32, 0.0078, -0.35)
  SetUnitPos(local8, -0.52, 0.0078, -0.05)
  SetUnitPos(local9, -0.74, 0.0078, -0.6)
  SetEventMoveSpeedRate(local9, 0.3)
  SetEventMoveSpeedRate(0, 0.6)
  SetUnitDir(0, 3)
  SetUnitDir(local8, 3)
  SetUnitDir(local9, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local8)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local9)
  EventCameraMode()
  SetCameraPos(-0.6, 0.0078, -0.55)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  local5, local6, local7 = GetMidpoint(local9, 0)
  MoveCamera(15, local5, local6, local7 + -0.25)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local8, 1)
  WaitTime(1)
  EndEmotion(local8)
  local5, local6, local7 = GetUnitPos(local9)
  MoveCamera(15, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  CharCameraMode(local9)
  WaitTime(0.5)
  SetUnitDir(local9, 0)
  WaitTime(1)
  StartEmotion(local9, 10)
  WaitTime(1.5)
  EndEmotion(local9)
  WaitTime(0.5)
  MoveUnit(local9, -0.1, 0, -0.2, true)
  WaitMoveUnit(local9)
  WaitTime(0.5)
  StartEmotion(local9, 10)
  WaitTime(1.5)
  EndEmotion(local9)
  WaitTime(1.5)
  SetUnitDir(local9, 1)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(local9, 0.1, 0, 0.2, true)
  WaitMoveUnit(local9)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EventCameraMode()
  local5, local6, local7 = GetUnitPos(local9)
  MoveCamera(15, local5, local6, local7 + -0.25)
  local5, local6, local7 = GetMidpoint(local9, 0)
  MoveCamera(15, local5, local6, local7 + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, -0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartEmotion(local9, 10)
  WaitTime(1.5)
  EndEmotion(local9)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local8, 0, 1)
  WaitTime(1.5)
  JumpUnit(local9, 0.4)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(0)
  MoveCamera(15, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  CharCameraMode(0)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, -0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(11)
  EventCameraMode()
  local5, local6, local7 = GetUnitPos(0)
  SetCameraPos(local5, local6, local7 + -0.25)
  local5, local6, local7 = GetMidpoint(local9, 0)
  MoveCamera(15, local5, local6, local7 + -0.25)
  WaitTime(0.5)
  StartAutoEmotion(0, 17, 1)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local8)
  UnloadUnit(local9)
  SetGameProgress(411)
  UnloadMesData()
  OffGameFlag(4000)
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local4)
  Fadein(true, true, 60)
  WaitFade()
end
