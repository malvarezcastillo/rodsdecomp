local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -3
MapInfo.Camera.Z0 = -3
MapInfo.Camera.X1 = 3
MapInfo.Camera.Z1 = 3
local1 = 0
local local2 = GetMultiDungeonType()
local local3 = GetMultiDungeonNo()
local local4 = 0
local local5, local6, local7, local8 = GetMultiDungeonRoute(local3)
if GetMultiDungeonFloor() % 5 == 0 then
  MapInfo.AreaNum = 0
  MapInfo.Pos[1] = {
    X = 0,
    Y = 0.0078,
    Z = -0.15
  }
  MapInfo.PosNum = 1
  local local9 = GetMultiDungeonEnemy(local3, 0)
  MapInfo.FixNpcInfo[1] = {
    ID = local9,
    Size = 2,
    Attr = 1,
    ScriptName = "/script/event/multi_boss.lbn",
    X = 0,
    Y = 0.0078,
    Z = -1.5
  }
  MapInfo.FixNpcInfoNum = 1
  return
end
if local5 then
  local1 = local1 + 1
  local4 = local3 - 3
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -1,
    Y0 = -1,
    Z0 = -3.25,
    X1 = 1,
    Y1 = 1,
    Z1 = -2.95,
    Action = 3,
    MapType = local2,
    MapNo = local4,
    PosNo = 3
  }
end
if local6 then
  local1 = local1 + 1
  local4 = local3 + 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = 3.0500000000000003,
    Y0 = -1,
    Z0 = -1,
    X1 = 3.35,
    Y1 = 1,
    Z1 = 1,
    Action = 3,
    MapType = local2,
    MapNo = local4,
    PosNo = 4
  }
end
if local7 then
  local1 = local1 + 1
  local4 = local3 + 3
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -1,
    Y0 = -1,
    Z0 = 3.15,
    X1 = 1,
    Y1 = 1,
    Z1 = 3.4499999999999997,
    Action = 3,
    MapType = local2,
    MapNo = local4,
    PosNo = 1
  }
end
if local8 then
  local1 = local1 + 1
  local4 = local3 - 1
  MapInfo.Area[local1] = {
    Type = 1,
    X0 = -3.35,
    Y0 = -1,
    Z0 = -1,
    X1 = -3.0500000000000003,
    Y1 = 1,
    Z1 = 1,
    Action = 3,
    MapType = local2,
    MapNo = local4,
    PosNo = 2
  }
end
if GetMultiDungeonGoal() == local3 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 0,
    Y = 0.0078,
    Z = 0,
    Radius = 0.15,
    Action = 4,
    MapType = local2,
    MapNo = 0,
    PosNo = 0
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -0.15
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = -2.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.8,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0.0078,
  Z = 2.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -2.8,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local local10 = {}
local local11 = GetMultiDungeonArea(local3)
if local11 <= 13 then
  local10[1] = {0, -0.5}
  local10[2] = {-1.5, -1.5}
  local10[3] = {1.5, 1.5}
  local10[4] = {1.5, -1.5}
  local10[5] = {-1.5, 1.5}
elseif local11 <= 16 then
  local10[1] = {0, 0}
  local10[2] = {0, -1}
  local10[3] = {0, 1}
  local10[4] = {0, -2}
  local10[5] = {0, 2}
elseif local11 <= 19 then
  local10[1] = {0, 0}
  local10[2] = {-1, 0}
  local10[3] = {1, 0}
  local10[4] = {-2, 0}
  local10[5] = {2, 0}
else
  local10[1] = {0, 0}
  local10[2] = {0, -2}
  local10[3] = {2, 0}
  local10[4] = {0, 2}
  local10[5] = {-2, 0}
end
local local12 = GetMultiDungeonGimmick()
local1 = 0
for local13 = 0, 4 do
  local local14 = GetMultiDungeonEnemy(local3, local13)
  if local14 ~= -1 then
    local1 = local1 + 1
    MapInfo.FixNpcInfo[local1] = {
      ID = local14,
      Size = 2,
      Attr = 1,
      ScriptName = "",
      X = local10[local13 + 1][1],
      Y = 0.0078,
      Z = local10[local13 + 1][2]
    }
    if local14 >= 256 then
      local14 = local14 - 256
      MapInfo.FixNpcInfo[local1].ID = local14
      MapInfo.FixNpcInfo[local1].Attr = 2
      MapInfo.FixNpcInfo[local1].ScriptName = "GIMMICK"
      if local14 == 70 then
        MapInfo.FixNpcInfo[local1].GimmickType = 0
      elseif local14 == 71 then
        MapInfo.FixNpcInfo[local1].GimmickType = 1
      elseif local14 == 72 then
        MapInfo.FixNpcInfo[local1].GimmickType = 2
      elseif local14 == 73 then
        MapInfo.FixNpcInfo[local1].GimmickType = 3
      elseif local14 == 74 then
        MapInfo.FixNpcInfo[local1].GimmickType = 4
      end
    end
  end
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(8)
