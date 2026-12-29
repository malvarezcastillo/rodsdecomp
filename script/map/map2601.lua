local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.05
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 0.05
MapInfo.Camera.Z1 = -6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.1,
  Y0 = -2,
  Z0 = -12,
  X1 = -6.3,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.1,
  Y0 = -2,
  Z0 = -12,
  X1 = 0.30000000000000004,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 26,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -5.9,
  X1 = 0,
  Y1 = 2,
  Z1 = -5.7,
  Action = 0,
  MapType = 26,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(741) == true and CheckGameFlag(744) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 38,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0035h.lbn",
    X = -1.4073,
    Y = 0.0078,
    Z = -11.050600000000001
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.0164,
  Y = 0.0078,
  Z = -10.2083
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.9558,
  Y = 0.0078,
  Z = -9.5186
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.7273,
  Y = 0.0078,
  Z = -7.2305
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(8)
