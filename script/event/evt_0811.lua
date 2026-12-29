do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function JumpUnit(unit, height) -- lines 994-1005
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

  local function MoveCameraToUnit(unit, duration) -- lines 1007-1009
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local4(arg5, arg6, arg7) -- lines 1011-1017
    local1.a, local1.b, local1.c = GetUnitPos(arg5)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg6)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(arg7, local1.ra, local1.rb, local1.rc - 0.05 + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1019-1096
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.ra = (local1.ax1 + local1.ax2) / 2
    local1.rb = (local1.by1 + local1.by2) / 2
    local1.rc = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1098-1101
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local local7 = GetCameraDist()
  ChangeCameraDist(133)
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 10.3, 0.5078, -8.23)
  SetUnitPos(local1.LICIRU, 10.1, 0.5078, -7.3)
  SetUnitPos(local1.VISERUK, 10, 0.5078, -7.76)
  SetUnitPos(local1.RUCIFY, 10.7, 0.5078, -7.43)
  SetUnitDir(0, 1)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  EventCameraMode()
  MoveCameraBetween3(0, local1.RUCIFY, local1.LICIRU, 10)
  LoadMesData("d0811.msg")
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  MoveUnit(0, 0, 0, 0.2, true)
  SetUnitDir(0, 0)
  WaitTime(0.3)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(0)
  StartEmotion(local1.LICIRU, 22)
  JumpUnit(local1.LICIRU, 0.5)
  JumpUnit(local1.LICIRU, 0.5)
  MoveUnit(local1.LICIRU, 0.1, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(1)
  EndEmotion(local1.LICIRU)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -0.1, 0, -0.1, true)
  WaitTime(0.5)
  SetMes(2)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.LICIRU, 1)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(3)
  StartEmotion(local1.RUCIFY, 10)
  WaitTime(1.5)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 6)
  PlaySe(547)
  WaitTime(1)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(4)
  SetUnitDir(local1.RUCIFY, 0)
  WaitTime(0.3)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  SetMes(5)
  StartAutoEmotion(0, 0, 1, 96, true)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.VISERUK, 10, 1.5)
  JumpUnit(local1.LICIRU, 0.5)
  WaitTime(0.5)
  SetMes(6)
  StartEmotion(local1.RUCIFY, 10)
  WaitTime(1.5)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(7)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(8)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  CharCameraMode(local1.RUCIFY)
  MoveUnit(local1.RUCIFY, -0.15, 0, 0.9, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(9)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(1)
  SetCameraToUnit(local1.RUCIFY)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(11)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUCIFY, 30)
  WaitMoveCamera()
  CharCameraMode(local1.RUCIFY)
  StartEmotion(local1.RUCIFY, 22)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(12)
  EndEmotion(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -1.3, 0, 3, true)
  WaitTime(1)
  SetCameraToUnit(local1.RUCIFY)
  WaitTime(1)
  local4(0, local1.LICIRU, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 0)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.LICIRU, 2)
  SetMes(14)
  WaitTime(0.5)
  MoveUnit(0, 0.1, 0, -1.5, true)
  WaitTime(0.3)
  MoveUnit(local1.VISERUK, 0.25, 0, -1.5, true)
  WaitTime(0.3)
  MoveUnit(local1.LICIRU, 0.15, 0, -1.5, true)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  OffGameFlag(4000)
  GuildPartyOut(2)
  DispExtraCharacter(true)
  GuildMenu(2)
  Fadeout(true, false, 0, 1)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  ChangeScript("/script/event/evt_0801.lbn")
  return
end
