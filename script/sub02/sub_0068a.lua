if CheckGameFlag(1432) == true then
  ChangeScript("/script/sub02/sub_0068c.lbn")
  return
elseif CheckGameFlag(1427) == true then
  ChangeScript("/script/sub02/sub_0068d.lbn")
  return
elseif CheckGameFlag(1427) == false then
  ChangeScript("/script/sub02/sub_0068e.lbn")
  return
end
